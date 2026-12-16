#include "../include/CSVWriter.hpp"

CSVWriter::CSVWriter(const std::string& filename) {
    file_.open(filename);
    if (!file_.is_open()) {
        throw FileIOException(filename);
    }
}

CSVWriter::~CSVWriter() {
    if (file_.is_open()) {
        file_.close();
    }
}

void CSVWriter::writeHeader(const std::string& header) {
    if (file_.is_open()) {
        file_ << header << "\n";
    }
}

void CSVWriter::writeRow(const std::string& row) {
    if (file_.is_open()) {
        file_ << row << "\n";
    }
}

