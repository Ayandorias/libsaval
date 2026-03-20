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
#include <random>
#include <sstream>
#include <iomanip>
//// end system includes

//// begin project specific includes
#include "sival/utils/uuid.hpp"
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

namespace SiVAL {
//// begin public member methods
/**************************************************************************************************/
/**
 *
 */
uuid::uuid() {
}

/**************************************************************************************************/
/**
 *
 */
uuid::~uuid() {
}
std::string uuid::createUuid() {
    // Statische Instanzen, damit die Entropie-Quelle nur einmal initialisiert wird
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<uint32_t> dis(0, 15);
    static const char* digits = "0123456789abcdef";

    std::string uuid = "xxxxxxxx-xxxx-4xxx-yxxx-xxxxxxxxxxxx";

    for (char& c : uuid) {
        if (c == 'x') {
            c = digits[dis(gen)];
        } else if (c == 'y') {
            // RFC 4122 Variante: Bits setzen für 8, 9, a, oder b
            c = digits[(dis(gen) & 0x3) | 0x8];
        }
    }

    return uuid;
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
}