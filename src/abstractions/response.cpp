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
//// end system includes

//// begin project specific includes
#include "sival/abstractions/response.hpp"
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

namespace SiVAL::Engine {
//// begin public member methods
AbstractResponse::AbstractResponse(ResponseType type, AbstractEnclosure &enclosure)
    : m_type(type), m_enclosure(enclosure) {
}

AbstractResponse::~AbstractResponse() {
}
void AbstractResponse::setDriver(SiVAL::Engine::RoleConfig config) {
    m_driver = config.driver;
    m_count = config.count;
}
void AbstractResponse::setDriver(std::shared_ptr<const AbstractDriver> driver, int count) {
    m_driver = driver;
    m_count = count;
}
void AbstractResponse::setEnclosure(AbstractEnclosure &enclosure) {
    m_enclosure = enclosure;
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
