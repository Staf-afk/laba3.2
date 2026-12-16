#include <QApplication>
#include <QMainWindow>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>
#include <QLabel>
#include <QComboBox>
#include <QSpinBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QFormLayout>
#include <QRandomGenerator>
#include <QFileDialog>
#include <QGroupBox>
#include <QToolBar>
#include <QProgressBar>
#include <QFile>
#include <QTextStream>

#include "../include/Person.hpp"
#include "../include/TreeDictionary.hpp"
#include "../include/HashDictionary.hpp"
#include "../include/Histogram.hpp"
#include "../include/AlphabetIndex.hpp"
#include "../include/Indexer.hpp"
#include "../include/Timer.hpp"
#include "../include/CSVWriter.hpp"

#include <vector>
#include <string>
#include <sstream>
#include <tuple>
#include <algorithm>
#include <cstddef>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow() {
        setWindowTitle("ЛР-2: Сравнение алгоритмов поиска и обработки данных");
        resize(1200, 800);

        tabs = new QTabWidget(this);
        setCentralWidget(tabs);

        QToolBar* toolbar = addToolBar("Инструменты");
        QPushButton* btnExport = new QPushButton("Экспорт замеров в CSV");
        toolbar->addWidget(btnExport);

        connect(btnExport, &QPushButton::clicked, this, [this]() {
            if (lastResults.isEmpty()) {
                QMessageBox::warning(this, "Внимание", "Сначала запустите любой тест!");
                return;
            }
            
            QString fileName = QFileDialog::getSaveFileName(this, "Сохранить CSV", "benchmark.csv", "CSV Files (*.csv)");
            if (fileName.isEmpty()) return;

            try {
                CSVWriter writer(fileName.toStdString());
                writer.writeHeader("Task,Algorithm,Time_Microseconds");
                
                for (const auto& row : lastResults) {
                    writer.writeRow(row[0].toStdString() + "," + row[1].toStdString() + "," + row[2].toStdString());
                }
                
                QMessageBox::information(this, "Успех", "Данные успешно экспортированы в CSV!");
            } catch (const std::exception& e) {
                QMessageBox::critical(this, "Ошибка", QString("Не удалось сохранить: %1").arg(e.what()));
            }
        });

        loadTestData("../people.txt");

        setupHistogramTab();
        setupAlphabetTab();
        setupIndexerTab();
    }

private:
    QTabWidget* tabs;
    std::vector<Person> testPeople;
    QList<QStringList> lastResults;
    QTextEdit* peopleViewer = nullptr;

    void loadTestData(const QString& filename) {
        testPeople.clear();
        QFile file(filename);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            file.setFileName("people.txt");
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
                QMessageBox::critical(this, "Ошибка", "Не удалось открыть people.txt!");
                return;
            }
        }

        QTextStream in(&file);
        std::size_t id = 1;
        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (line.isEmpty()) continue;

            QStringList parts = line.split(", ");
            if (parts.size() < 2) continue;

            QString fio = parts[0];
            QString dateStr = parts[1];

            QStringList dateParts = dateStr.split(".");
            std::size_t year = (dateParts.size() == 3) ? dateParts[2].toULongLong() : 2000;

            QStringList nameParts = fio.split(" ");
            std::string lastName = nameParts.size() > 0 ? nameParts[0].toStdString() : "Unknown";
            std::string firstName = nameParts.size() > 1 ? nameParts[1].toStdString() : "Unknown";

            testPeople.emplace_back(id++, firstName, lastName, year);
        }
        file.close();
    }

    void setupHistogramTab() {
        auto* tab = new QWidget();
        auto* layout = new QVBoxLayout(tab);

        auto* controls = new QHBoxLayout();
        QSpinBox* spinBins = new QSpinBox();
        spinBins->setRange(1, 50);
        spinBins->setValue(10);
        
        QPushButton* btnRun = new QPushButton("Построить и Сравнить");
        QPushButton* btnShowPeople = new QPushButton("Показать исходных людей");
        
        controls->addWidget(new QLabel("Количество корзин:"));
        controls->addWidget(spinBins);
        controls->addWidget(btnRun);
        controls->addWidget(btnShowPeople);
        controls->addStretch();
        
        QTableWidget* table = new QTableWidget();
        table->setColumnCount(7);
        table->setHorizontalHeaderLabels({"Структура", "Диапазон", "Кол-во", "Визуализация", "Min(ID)", "Max(ID)", "Avg(ID)"});
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

        peopleViewer = new QTextEdit();
        peopleViewer->setReadOnly(true);
        peopleViewer->setVisible(false);

        layout->addLayout(controls);
        layout->addWidget(table);
        layout->addWidget(peopleViewer);
        tabs->addTab(tab, "1. Гистограмма (И-1)");

        connect(btnShowPeople, &QPushButton::clicked, this, [this]() {
            if (peopleViewer->isVisible()) {
                peopleViewer->setVisible(false);
                return;
            }
            QString out = QString("Всего: %1\n\n").arg(testPeople.size());
            for (const auto& p : testPeople) {
                out += QString::fromStdString(p.lastName + " " + p.firstName + " (" + std::to_string(p.birthYear) + ")\n");
            }
            peopleViewer->setText(out);
            peopleViewer->setVisible(true);
        });

        connect(btnRun, &QPushButton::clicked, this, [this, spinBins, table]() {
            table->setRowCount(0);
            int bins = spinBins->value();
            
            auto criterion = [](const Person& p) { return static_cast<double>(p.birthYear); };
            auto statCriterion = [](const Person& p) { return static_cast<double>(p.id); };

            Timer t1;
            TreeDictionary<Range, BucketStats> treeDict;
            Histogram::build(treeDict, testPeople, 1950, 2015, bins, criterion, statCriterion);
            long long timeTree = t1.elapsedMicroseconds();

            Timer t2;
            HashDictionary<Range, BucketStats> hashDict;
            Histogram::build(hashDict, testPeople, 1950, 2015, bins, criterion, statCriterion);
            long long timeHash = t2.elapsedMicroseconds();

            auto results = treeDict.rangeQuery({1950, 2015}, {2015, 2020});
            
            int maxCount = 1;
            for (const auto& r : results) if (r.second.count > maxCount) maxCount = r.second.count;

            table->setRowCount(results.size());
            for (size_t i = 0; i < results.size(); ++i) {
                table->setItem(i, 0, new QTableWidgetItem("Tree/Hash"));
                table->setItem(i, 1, new QTableWidgetItem(QString("[%1 - %2)").arg(results[i].first.low).arg(results[i].first.high)));
                table->setItem(i, 2, new QTableWidgetItem(QString::number(results[i].second.count)));
                
                QProgressBar* bar = new QProgressBar();
                bar->setRange(0, maxCount);
                bar->setValue(results[i].second.count);
                bar->setTextVisible(false);
                table->setCellWidget(i, 3, bar);

                table->setItem(i, 4, new QTableWidgetItem(QString::number(results[i].second.min_val)));
                table->setItem(i, 5, new QTableWidgetItem(QString::number(results[i].second.max_val)));
                table->setItem(i, 6, new QTableWidgetItem(QString::number(results[i].second.getAverage())));
            }

            QMessageBox::information(this, "Время", 
                QString("Tree: %1 мкс\nHash: %2 мкс").arg(timeTree).arg(timeHash));

            lastResults.clear();
            lastResults.append({"Histogram", "TreeDictionary", QString::number(timeTree)});
            lastResults.append({"Histogram", "HashDictionary", QString::number(timeHash)});
        });
    }

    void setupAlphabetTab() {
        auto* tab = new QWidget();
        auto* layout = new QVBoxLayout(tab);

        QTextEdit* inputText = new QTextEdit();
        inputText->setText("The quick brown fox jumps over the lazy dog. This is a simple text for testing the alphabet index.");

        auto* controls = new QHBoxLayout();
        QSpinBox* spinPageSize = new QSpinBox();
        spinPageSize->setRange(10, 1000);
        spinPageSize->setValue(50);
        
        QPushButton* btnRun = new QPushButton("Построить и Сравнить");
        
        controls->addWidget(new QLabel("Размер страницы:"));
        controls->addWidget(spinPageSize);
        controls->addWidget(btnRun);
        controls->addStretch();

        QTextEdit* outputText = new QTextEdit();
        outputText->setReadOnly(true);

        layout->addWidget(new QLabel("<b>Текст:</b>"));
        layout->addWidget(inputText);
        layout->addLayout(controls);
        layout->addWidget(new QLabel("<b>Указатель:</b>"));
        layout->addWidget(outputText);
        tabs->addTab(tab, "2. Алфавитный указатель (И-4)");

        connect(btnRun, &QPushButton::clicked, this, [this, inputText, spinPageSize, outputText]() {
            outputText->clear();
            std::string text = inputText->toPlainText().toStdString();
            int pageSize = spinPageSize->value();

            Timer t1;
            TreeDictionary<std::string, std::vector<int>> treeDict;
            AlphabetIndex::build(treeDict, text, pageSize);
            long long timeTree = t1.elapsedMicroseconds();

            Timer t2;
            HashDictionary<std::string, std::vector<int>> hashDict;
            AlphabetIndex::build(hashDict, text, pageSize);
            long long timeHash = t2.elapsedMicroseconds();

            auto results = treeDict.rangeQuery("", "zzzzzzzzzzzzzzzzzzz");
            
            QString out;
            for (const auto& pair : results) {
                out += QString::fromStdString(pair.first) + ": ";
                for (int page : pair.second) {
                    out += QString::number(page) + " ";
                }
                out += "\n";
            }
            outputText->setText(out);

            QMessageBox::information(this, "Время", 
                QString("Tree: %1 мкс\nHash: %2 мкс").arg(timeTree).arg(timeHash));
            
            lastResults.clear();
            lastResults.append({"AlphabetIndex", "TreeDictionary", QString::number(timeTree)});
            lastResults.append({"AlphabetIndex", "HashDictionary", QString::number(timeHash)});
        });
    }

    void setupIndexerTab() {
        auto* tab = new QWidget();
        auto* layout = new QVBoxLayout(tab);

        auto* controls = new QHBoxLayout();
        QComboBox* comboAttr = new QComboBox();
        comboAttr->addItems({"Год рождения", "Фамилия + Имя"});
        
        QLineEdit* inputLow = new QLineEdit("А");
        QLineEdit* inputHigh = new QLineEdit("Я");
        
        QPushButton* btnRun = new QPushButton("Построить и найти");

        controls->addWidget(new QLabel("Индекс:"));
        controls->addWidget(comboAttr);
        controls->addWidget(new QLabel("От:"));
        controls->addWidget(inputLow);
        controls->addWidget(new QLabel("До:"));
        controls->addWidget(inputHigh);
        controls->addWidget(btnRun);

        QTextEdit* outputText = new QTextEdit();
        outputText->setReadOnly(true);

        layout->addLayout(controls);
        layout->addWidget(new QLabel("<b>Результаты:</b>"));
        layout->addWidget(outputText);
        tabs->addTab(tab, "3. Индексирование (И-5)");

        connect(btnRun, &QPushButton::clicked, this, [this, comboAttr, inputLow, inputHigh, outputText]() {
            outputText->clear();
            QString mode = comboAttr->currentText();
            QString out;

            if (mode == "Год рождения") {
                std::size_t low = inputLow->text().toULongLong();
                std::size_t high = inputHigh->text().toULongLong();

                TreeDictionary<std::size_t, std::vector<const Person*>> treeIndex;
                Timer t1;
                Indexer<std::size_t>::build(treeIndex, testPeople, [](const Person& p) { return p.birthYear; });
                auto results = treeIndex.rangeQuery(low, high);
                long long timeTree = t1.elapsedMicroseconds();

                out += QString("Найдено: %1\nВремя: %2 мкс\n\n").arg(results.size()).arg(timeTree);
                for (const auto& pair : results) {
                    out += QString("Год: %1 -> %2 чел.\n")
                           .arg(static_cast<qulonglong>(pair.first))
                           .arg(pair.second.size());
                }
                lastResults.clear();
                lastResults.append({"Indexer_Year", "TreeDictionary", QString::number(timeTree)});
            } else {
                std::string lowLast = inputLow->text().toStdString();
                std::string highLast = inputHigh->text().toStdString();
                std::tuple<std::string, std::string> low(lowLast, "");
                std::tuple<std::string, std::string> high(highLast, "zzzzzzzzz");

                TreeDictionary<std::tuple<std::string, std::string>, std::vector<const Person*>> treeIndex;
                Timer t1;
                Indexer<std::tuple<std::string, std::string>>::build(treeIndex, testPeople, 
                    [](const Person& p) { return std::make_tuple(p.lastName, p.firstName); });
                auto results = treeIndex.rangeQuery(low, high);
                long long timeTree = t1.elapsedMicroseconds();

                out += QString("Найдено: %1\nВремя: %2 мкс\n\n").arg(results.size()).arg(timeTree);
                for (const auto& pair : results) {
                    out += QString("%1 %2 -> %3 чел.\n")
                        .arg(QString::fromStdString(std::get<0>(pair.first)))
                        .arg(QString::fromStdString(std::get<1>(pair.first)))
                        .arg(pair.second.size());
                }
                lastResults.clear();
                lastResults.append({"Indexer_Name", "TreeDictionary", QString::number(timeTree)});
            }
            outputText->setText(out);
        });
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    
    MainWindow window;
    window.show();
    return app.exec();
}

#include "main.moc"