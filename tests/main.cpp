#include <algorithm>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>
#include "../include/BinaryTree.hpp"
#include "../include/TreeDictionary.hpp"
#include "../include/HashDictionary.hpp"
#include "../include/Histogram.hpp"
#include "../include/AlphabetIndex.hpp"
#include "../include/Indexer.hpp"

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"

class LabTests {
private:
    int passed = 0;
    int failed = 0;

    using Numbers = std::vector<int>;
    using Group = std::vector<const Person*>;

    const std::vector<Person> people = {
        {1, "Ivan", "Petrov", 2000},
        {2, "Anna", "Ivanova", 1999},
        {3, "Ivan", "Petrov", 2000},
        {4, "Oleg", "Petrov", 2001}
    };

    void assertTrue(bool condition, const std::string& testName) {
        if (condition) {
            std::cout << GREEN << "  [OK] " << RESET
                      << testName << std::endl;
            passed++;
        } else {
            std::cout << RED << "  [FAIL] " << RESET
                      << testName << std::endl;
            failed++;
        }
    }

    template<typename T>
    void assertEqual(T expected, T actual, const std::string& testName) {
        if (expected == actual) {
            std::cout << GREEN << "  [OK] " << RESET
                      << testName << std::endl;
            passed++;
        } else {
            std::cout << RED << "  [FAIL] " << RESET
                      << testName
                      << " (ожидалось: " << expected
                      << ", получено: " << actual << ")"
                      << std::endl;
            failed++;
        }
    }

    template<typename E, typename F>
    void assertThrows(F action, const std::string& testName) {
        try {
            action();
            assertTrue(false, testName);
        } catch (const E&) {
            assertTrue(true, testName);
        } catch (...) {
            assertTrue(false, testName + " (другое исключение)");
        }
    }

public:
    void testBinaryTree() {
        std::cout << "\n--- Тесты BinaryTree ---" << std::endl;

        BinaryTree<int> tree;

        assertTrue(tree.empty(), "Пустое дерево");

        assertThrows<EmptyTreeException>([&]() {
            tree.findByPath("");
        }, "Поиск в пустом дереве");

        for (int x : {4, 2, 6, 1, 3, 5, 7, 4}) {
            tree.insertNode(x);
        }

        assertEqual((size_t)7, tree.size(), "Повторная вставка");

        assertTrue(
            tree.traverse(Traversal::KLP) == Numbers{4, 2, 1, 3, 6, 5, 7},
            "Прямой обход"
        );

        assertTrue(
            tree.traverse(Traversal::LKP) == Numbers{1, 2, 3, 4, 5, 6, 7},
            "Симметричный обход"
        );

        assertTrue(
            tree.traverse(Traversal::LPK) == Numbers{1, 3, 2, 5, 7, 6, 4},
            "Обратный обход"
        );

        assertEqual(3, tree.findByPath("LR"), "Поиск по пути");

        assertThrows<InvalidPathException>([&]() {
            tree.findByPath("X");
        }, "Некорректный путь");

        auto mapped = tree.map<int>([](int x) {
            return x * 2;
        });

        assertTrue(
            mapped.traverse(Traversal::LKP) == Numbers{2, 4, 6, 8, 10, 12, 14},
            "Map - умножение на 2"
        );

        auto filtered = tree.where([](int x) {
            return x > 4;
        });

        assertTrue(
            filtered.traverse(Traversal::LKP) == Numbers{5, 6, 7},
            "Where - элементы больше 4"
        );

        int sum = tree.reduce<int>(
            Traversal::LKP,
            0,
            [](int a, int b) {
                return a + b;
            }
        );

        assertEqual(28, sum, "Reduce - сумма элементов");

        auto copy = tree;

        assertTrue(
            tree.remove(1) && !tree.contains(1),
            "Удаление листа"
        );

        assertTrue(
            tree.remove(2) && tree.contains(3),
            "Удаление узла с одним потомком"
        );

        assertTrue(
            tree.remove(4) && !tree.contains(4),
            "Удаление корня с двумя потомками"
        );

        assertTrue(
            !tree.remove(99),
            "Удаление отсутствующего элемента"
        );

        assertTrue(
            copy.contains(1) && copy.contains(4),
            "Независимость копии дерева"
        );

        tree.balance();

        assertTrue(
            tree.traverse(Traversal::LKP) == Numbers{3, 5, 6, 7},
            "Балансировка дерева"
        );
    }

    template<template<typename, typename> class D>
    void testDictionary() {
        std::cout << "\n--- Тесты словаря ---" << std::endl;

        D<int, int> dict;
        int value = 0;

        assertTrue(
            dict.size() == 0 && !dict.find(1, value),
            "Пустой словарь"
        );

        for (int key : {3, 1, 5, 2, 4}) {
            dict.insert(key, key * 10);
        }

        assertTrue(
            dict.contains(3) && dict.find(3, value) && value == 30,
            "Поиск существующего ключа"
        );

        dict.insert(3, 99);

        assertTrue(
            dict.find(3, value) && value == 99,
            "Обновление значения по ключу"
        );

        assertEqual(
            (size_t)5,
            dict.size(),
            "Размер после обновления значения"
        );

        auto rows = dict.rangeQuery(2, 4);

        std::sort(rows.begin(), rows.end());

        using Rows = std::vector<std::pair<int, int>>;

        assertTrue(
            rows == Rows{{2, 20}, {3, 99}, {4, 40}},
            "Поиск по диапазону с включенными границами"
        );

        assertTrue(
            dict.rangeQuery(3, 3) == Rows{{3, 99}},
            "Поиск по одинаковым границам"
        );

        assertTrue(
            dict.rangeQuery(7, 9).empty(),
            "Пустой диапазон"
        );

        assertTrue(
            dict.rangeQuery(5, 1).empty(),
            "Обратный диапазон"
        );

        assertTrue(
            dict.remove(3) && !dict.contains(3),
            "Удаление существующего ключа"
        );

        assertTrue(
            !dict.remove(3),
            "Повторное удаление ключа"
        );

        dict.clear();

        assertTrue(
            dict.size() == 0 && !dict.contains(1),
            "Очистка словаря"
        );
    }

    template<template<typename, typename> class D>
    void testHistogram() {
        std::cout << "\n--- Тесты Histogram ---" << std::endl;

        D<Range, BucketStats> hist;

        auto year = [](const Person& p) {
            return p.birthYear;
        };

        auto id = [](const Person& p) {
            return p.id;
        };

        Histogram::build(
            hist, {}, 1990, 2010, 1, year, id
        );

        assertTrue(
            hist.size() == 0,
            "Гистограмма для пустого набора данных"
        );

        Histogram::build(
            hist, people, 1990, 2010, 1, year, id
        );

        BucketStats stats;

        assertTrue(
            hist.find({1990, 2010}, stats),
            "Поиск существующей корзины"
        );

        assertEqual(
            4,
            stats.count,
            "Все элементы попали в одну корзину"
        );

        assertEqual(
            1.0,
            stats.min_val,
            "Минимальное значение"
        );

        assertEqual(
            4.0,
            stats.max_val,
            "Максимальное значение"
        );

        assertEqual(
            10.0,
            stats.sum,
            "Сумма значений"
        );

        assertEqual(
            2.5,
            stats.getAverage(),
            "Среднее арифметическое"
        );

        hist.clear();

        Histogram::build(
            hist, people, 2, 4, 2, id, year
        );

        assertTrue(
            hist.find({2, 3}, stats) &&
            stats.count == 1 &&
            stats.sum == 1999,
            "Попадание в интервал [2, 3)"
        );

        assertTrue(
            hist.find({3, 4}, stats) &&
            stats.count == 1 &&
            stats.sum == 2000,
            "Попадание в интервал [3, 4)"
        );

        assertEqual(
            (size_t)2,
            hist.size(),
            "Исключение элементов вне диапазона"
        );

        assertThrows<InvalidArgumentException>([&]() {
            Histogram::build(
                hist, people, 0, 10, 0, id, year
            );
        }, "Нулевое количество корзин");

        assertThrows<InvalidArgumentException>([&]() {
            Histogram::build(
                hist, people, 10, 10, 2, id, year
            );
        }, "Одинаковые границы гистограммы");
    }

    template<template<typename, typename> class D>
    void testAlphabetIndex() {
        std::cout << "\n--- Тесты AlphabetIndex ---" << std::endl;

        D<std::string, Numbers> dict;
        Numbers pages;

        AlphabetIndex::build(dict, "   ", 8);

        assertTrue(
            dict.size() == 0,
            "Пустой текст"
        );

        AlphabetIndex::build(
            dict,
            "ab   c def ghij x",
            8
        );

        assertTrue(
            dict.find("c", pages) && pages == Numbers{1},
            "Заполнение первой страницы наполовину"
        );

        assertTrue(
            dict.find("def", pages) && pages == Numbers{2},
            "Перенос слова на вторую страницу"
        );

        assertTrue(
            dict.find("ghij", pages) && pages == Numbers{2},
            "Точное заполнение страницы"
        );

        assertTrue(
            dict.find("x", pages) && pages == Numbers{3},
            "Перенос слова на третью страницу"
        );

        dict.clear();

        AlphabetIndex::build(
            dict,
            "a a a a a a",
            6
        );

        assertTrue(
            dict.find("a", pages) && pages == Numbers{1, 2, 3},
            "Отсутствие повторяющихся номеров страниц"
        );

        dict.clear();

        std::string text = "abcd";

        for (int i = 2; i <= 9; i++) {
            text += " abcdefgh";
        }

        AlphabetIndex::build(
            dict,
            text + " abcdef x",
            8
        );

        assertTrue(
            dict.find("abcdef", pages) && pages == Numbers{10},
            "Заполнение десятой страницы на 3/4"
        );

        assertTrue(
            dict.find("x", pages) && pages == Numbers{11},
            "Перенос слова на одиннадцатую страницу"
        );

        dict.clear();

        std::string word = u8"\u044f";

        AlphabetIndex::build(
            dict,
            word + " " + word,
            6
        );

        assertTrue(
            dict.find(word, pages) && pages == Numbers{1},
            "Обработка кириллицы UTF-8"
        );

        assertThrows<InvalidArgumentException>([&]() {
            AlphabetIndex::build(dict, "abc", 0);
        }, "Нулевой размер страницы");
    }

    template<template<typename, typename> class D>
    void testIndexer() {
        std::cout << "\n--- Тесты Indexer ---" << std::endl;

        D<std::size_t, Group> index;

        auto year = [](const Person& p) {
            return p.birthYear;
        };

        Group group;

        Indexer<std::size_t>::build(
            index, {}, year
        );

        assertTrue(
            index.size() == 0,
            "Индексирование пустого набора данных"
        );

        std::vector<Person> one{people[0]};

        Indexer<std::size_t>::build(
            index, one, year
        );

        assertTrue(
            index.find(2000, group) &&
            group == Group{&one[0]},
            "Индексирование одного элемента"
        );

        index.clear();

        Indexer<std::size_t>::build(
            index, people, year
        );

        assertEqual(
            (size_t)3,
            index.size(),
            "Количество уникальных годов рождения"
        );

        assertTrue(
            index.find(2000, group) &&
            group == Group{&people[0], &people[2]},
            "Поиск людей с одинаковым годом рождения"
        );

        assertTrue(
            !index.find(1980, group),
            "Поиск отсутствующего года рождения"
        );

        auto rows = index.rangeQuery(1999, 2000);

        std::sort(rows.begin(), rows.end());

        assertTrue(
            rows.size() == 2 &&
            rows[0].second == Group{&people[1]} &&
            rows[1].second == Group{&people[0], &people[2]},
            "Поиск по диапазону годов рождения"
        );

        assertTrue(
            index.rangeQuery(1900, 1950).empty(),
            "Диапазон без совпадений"
        );
    }

    void testCompositeKey() {
        std::cout << "\n--- Тесты составного ключа ---" << std::endl;

        using Key = std::tuple<std::string, std::string>;

        TreeDictionary<Key, Group> index;

        Indexer<Key>::build(
            index,
            people,
            [](const Person& p) {
                return Key{p.lastName, p.firstName};
            }
        );

        Group group;

        assertTrue(
            index.find({"Petrov", "Ivan"}, group) &&
            group == Group{&people[0], &people[2]},
            "Поиск по совпадающим имени и фамилии"
        );

        assertTrue(
            !index.contains({"Petrov", "Anna"}),
            "Поиск несуществующего составного ключа"
        );

        auto rows = index.rangeQuery(
            {"Petrov", "Ivan"},
            {"Petrov", "Oleg"}
        );

        assertTrue(
            rows.size() == 2 &&
            rows[1].second == Group{&people[3]},
            "Поиск по диапазону составных ключей"
        );
    }

    template<template<typename, typename> class D>
    void testAll(const std::string& name) {
        std::cout << "\n========================================";
        std::cout << "\nТестирование " << name;
        std::cout << "\n========================================";
        std::cout << std::endl;

        testDictionary<D>();
        testHistogram<D>();
        testAlphabetIndex<D>();
        testIndexer<D>();
    }

    int runAll() {
        std::cout << "\n========================================";
        std::cout << "\nМОДУЛЬНЫЕ ТЕСТЫ ЛАБОРАТОРНОЙ РАБОТЫ";
        std::cout << "\n========================================";
        std::cout << std::endl;

        testBinaryTree();

        testAll<TreeDictionary>("TreeDictionary");
        testAll<HashDictionary>("HashDictionary");

        testCompositeKey();

        std::cout << "\n========================================";
        std::cout << "\nИТОГ ТЕСТИРОВАНИЯ";
        std::cout << "\n========================================";
        std::cout << std::endl;

        if (failed == 0) {
            std::cout << GREEN
                      << "Все тесты пройдены успешно!"
                      << RESET << std::endl;
        } else {
            std::cout << RED
                      << "Некоторые тесты не пройдены!"
                      << RESET << std::endl;
        }

        std::cout << "Всего тестов: "
                  << passed + failed << std::endl;

        std::cout << GREEN << "Пройдено: "
                  << passed << RESET << std::endl;

        std::cout << RED << "Не пройдено: "
                  << failed << RESET << std::endl;

        std::cout << "========================================\n"
                  << std::endl;

        return failed == 0 ? 0 : 1;
    }
};

int main() {
    LabTests tests;
    return tests.runAll();
}



