#pragma once

// #include <stdexcept>
#include <string>
#include <sival/libsival.hpp>
#include <sival/libsival_export.hpp>

namespace SiVAL::Engine {

class LIB_SIVAL_EXPORT Exception : public std::exception {
public:
    const char* what() const noexcept override {
        return m_message.c_str();
    }
    const std::string errorMsg() const {
        return m_message;
    }
    const SiVAL::Engine::ErrorCode errorCode() const {
        return m_err;
    }

protected:
    Exception(const std::string &msg, SiVAL::Engine::ErrorCode err)
        : m_message(msg), m_err(err) {
    }
    std::string m_message;
    SiVAL::Engine::ErrorCode m_err;
};

namespace Exceptions {

class LIB_SIVAL_EXPORT OutOfRange : public Exception {
public:
    OutOfRange(const std::string &msg)
        : Exception(msg, SiVAL::Engine::ErrorCode::OutOfRange) {
    }
};

class LIB_SIVAL_EXPORT FileAccessError : public Exception {
public:
    FileAccessError(const std::string &msg)
        :Exception(msg, SiVAL::Engine::ErrorCode::FileAccessError) {
    }
};

class LIB_SIVAL_EXPORT DriverCreationException : public Exception {
public:
    DriverCreationException(const std::string &msg)
        : Exception(msg, SiVAL::Engine::ErrorCode::DriverCreation) {

    }
};
} // namespace Exception
} // namespace SiVAL
