#ifndef PDF_EXCEPTION_H
#define PDF_EXCEPTION_H

#include <exception>
#include <string>

namespace pdf {

class PDFException : public std::exception {
private:
    std::string message_;
    int error_code_;

public:
    explicit PDFException(const std::string& message, int code = -1)
        : message_(message), error_code_(code) {}

    const char* what() const noexcept override {
        return message_.c_str();
    }

    int error_code() const noexcept {
        return error_code_;
    }
};

class ParseException : public PDFException {
public:
    explicit ParseException(const std::string& message)
        : PDFException("Parse Error: " + message, 1) {}
};

class InvalidFormatException : public PDFException {
public:
    explicit InvalidFormatException(const std::string& message)
        : PDFException("Invalid Format: " + message, 2) {}
};

class StreamException : public PDFException {
public:
    explicit StreamException(const std::string& message)
        : PDFException("Stream Error: " + message, 3) {}
};

} // namespace pdf

#endif // PDF_EXCEPTION_H