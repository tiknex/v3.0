#include "zmogus.h"

Zmogus::Zmogus() { }

Zmogus::Zmogus(const std::string& vardas, const std::string& pavarde)
    : vardas_(vardas), pavarde_(pavarde) { }

Zmogus::~Zmogus() { }

Zmogus::Zmogus(const Zmogus& kitas)
    : vardas_(kitas.vardas_), pavarde_(kitas.pavarde_) { }

Zmogus& Zmogus::operator=(const Zmogus& kitas) {
    if (this != &kitas) {
        vardas_ = kitas.vardas_;
        pavarde_ = kitas.pavarde_;
    }
    return *this;
}
