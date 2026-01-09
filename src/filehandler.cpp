/*
 * libSiVAL
 *
 * Copyright (C) since 2025 Bruno Pierucki
 *
 * Author: Bruno Pierucki <b.pierucki@gmx.de>
 */

//// begin includes
//// end includes

//// begin system includes
#include <fstream>
#include <sstream>
//// end system includes

//// begin project specific includes
#include "sival/utils/filehandler.hpp"
#include "sival/core/exceptions.hpp"
//// end project specific includes

//// begin using namespaces
//// end using namespaces

//// begin global definition
//// end global definition

//// begin extern declaration
//// end extern declaration

//// begin static definitions
//// end static definitions

//// begin static functions
//// end static functions

namespace SiVAL::Engine::Utils {
//// begin public member methods
std::string FileHandler::readAll(const std::string& filePath)
{
    // 1. Datei öffnen (im binären Modus für exakte Größe, aber stringstream regelt Text)
    std::ifstream file(filePath, std::ios::in | std::ios::binary);

    if (!file.is_open()) {
        throw SiVAL::Engine::Exceptions::FileAccessError("Can't open file: " + filePath);
    }

    // 2. Inhalt in einen String-Stream lesen (effizienter Puffer)
    std::stringstream buffer;
    buffer << file.rdbuf();

    if (file.fail() && !file.eof()) {
        throw SiVAL::Engine::Exceptions::FileAccessError("Can't read: " + filePath);
    }

    return buffer.str();
}

void FileHandler::writeAll(const std::string& filePath, const std::string& content)
{
    // 1. Datei zum Schreiben öffnen (überschreiben)
    std::ofstream file(filePath, std::ios::out | std::ios::trunc);

    if (!file.is_open()) {
        throw SiVAL::Engine::Exceptions::FileAccessError("Can't create/open file: " + filePath);
    }

    // 2. Inhalt schreiben
    file << content;

    if (file.fail()) {
        throw SiVAL::Engine::Exceptions::FileAccessError("Can't write: " + filePath);
    }

    // Datei wird durch Destruktor von ofstream automatisch geschlossen
}
//// end public member methods

//// begin public member methods (internal use only)
//// end public member methods (internal use only)

//// begin protected member methods
//// end protected member methods

//// begin protected member methods (internal use only)
//// end protected member methods (internal use only)

//// begin private member methods
//// end private member methods

//// begin public slots
//// end public slots

//// begin protected slots
//// end protected slots

//// begin private slots
//// end private slots
}
