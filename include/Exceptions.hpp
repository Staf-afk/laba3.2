#pragma once
#include <stdexcept>
#include <string>

class LabException : public std::runtime_error {
public:
    explicit LabException(const std::string& msg)
        : std::runtime_error("[Lab] " + msg) {}
};

class TreeException : public LabException {
public:
    explicit TreeException(const std::string& msg)
        : LabException("[Tree] " + msg) {}
};

class EmptyTreeException : public TreeException {
public:
    explicit EmptyTreeException(const std::string& ctx = "")
        : TreeException("tree is empty" + (ctx.empty() ? "" : ": " + ctx)) {}
};

class ElementNotFoundException : public TreeException {
public:
    explicit ElementNotFoundException(const std::string& ctx = "")
        : TreeException("element not found" + (ctx.empty() ? "" : ": " + ctx)) {}
};

class InvalidFormatException : public TreeException {
public:
    explicit InvalidFormatException(const std::string& ctx)
        : TreeException("invalid format: " + ctx) {}
};

class InvalidPathException : public TreeException {
public:
    explicit InvalidPathException(const std::string& ctx)
        : TreeException("invalid path: " + ctx) {}
};

class DictionaryException : public LabException {
public:
    explicit DictionaryException(const std::string& msg)
        : LabException("[Dictionary] " + msg) {}
};

class KeyNotFoundException : public DictionaryException {
public:
    explicit KeyNotFoundException(const std::string& key)
        : DictionaryException("key not found: " + key) {}
};

class TaskException : public LabException {
public:
    explicit TaskException(const std::string& msg)
        : LabException("[Task] " + msg) {}
};

class InvalidArgumentException : public TaskException {
public:
    explicit InvalidArgumentException(const std::string& msg)
        : TaskException("invalid argument: " + msg) {}
};

class FileIOException : public LabException {
public:
    explicit FileIOException(const std::string& filename)
        : LabException("file I/O error: " + filename) {}
};


