#pragma once
#include <string>
#include <fstream>
#include "Exceptions.hpp"

class CSVWriter {
private:
    std::ofstream file_;

public:
    CSVWriter(const std::string& filename);
    
    ~CSVWriter();
    void writeHeader(const std::string& header);

    void writeRow(const std::string& row);
};

