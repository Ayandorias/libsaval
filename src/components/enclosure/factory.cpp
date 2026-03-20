/*
 * libSiVAL
 *
 * Copyright (C) since 2025 Bruno Pierucki
 *
 * Author: Bruno Pierucki <b.pierucki@gmx.de>
 */

//// begin includes
#include <nlohmann/json.hpp>
//// end includes

//// begin system includes
#include <sival/libsival.hpp>
#include <fstream>
//// end system includes

//// begin project specific includes
#include <sival/core/exceptions.hpp>
#include <sival/components/enclosure/factory.hpp>
#include <sival/components/enclosure/sealed.hpp>
#include <sival/components/enclosure/vented.hpp>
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

namespace SiVAL::Engine::Enclosure {

//// begin public member methods
std::unique_ptr<AbstractEnclosure> Factory::create(EnclosureType type, const std::string & filename) {
    // --- Step 1: Open and parse the JSON file once ---
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw SiVAL::Engine::Exceptions::FileAccessError("DriverFactory cannot open file: " + filename);
    }

    nlohmann::json data;
    try {
        file >> data;
    } catch (const nlohmann::json::parse_error& e) {
        throw SiVAL::Engine::Exceptions::DriverCreationException("DriverFactory failed to parse JSON: " + std::string(e.what()));
    }

    // // --- Step 2: Extract the actual type from the JSON data ---
    // const std::string actualType = data.at("general_info").value("speaker_type", "unknown");

    // // --- Step 3: Validate if the actual type matches the expected role ---
    // const std::string expectedTypeString = roleToString(expectedRole);
    // if (actualType != expectedTypeString) {
    //     throw InvalidDriverRoleException(expectedTypeString, actualType);
    // }

    // --- Step 4: Create the appropriate driver instance ---
    // The 'data' object is moved into the constructor.

    switch(type) {
    case SiVAL::Engine::EnclosureType::Sealed: {
        return std::make_unique<SiVAL::Engine::Enclosure::Sealed>(std::move(data), filename);
        break;
    }
    case SiVAL::Engine::EnclosureType::Vented: {
        break;
    }
    default: {}
    }

    return nullptr;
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
