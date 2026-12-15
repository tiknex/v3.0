#include "studentas.h"
#include <algorithm>
#include <iomanip>
#include <sstream>

static double vidurkis(const std::vector<int>& nd, int egz) {
    double suma = 0;
    for (int i = 0; i < (int)nd.size(); i++) {
        suma += nd[i];
    }
    suma += egz;
    return suma / (nd.size() + 1);
}

static double mediana(const std::vector<int>& nd, int egz) {
    std::vector<int> visos_reiksmes = nd;
    visos_reiksmes.push_back(egz);
    std::sort(visos_reiksmes.begin(), visos_reiksmes.end());

    int n = visos_reiksmes.size();
    if (n % 2 == 1) {
        return visos_reiksmes[n / 2];
    } else {
        return (visos_reiksmes[n/2 - 1] + visos_reiksmes[n/2]) / 2.0;
    }
}
Studentas::Studentas() : Zmogus(), egzaminas_(0), galVid_(0), galMed_(0) { }
Studentas::Studentas(const std::string& vardas, const std::string& pavarde,
                     const std::vector<int>& nd, int egzaminas)
    : Zmogus(vardas, pavarde), nd_(nd), egzaminas_(egzaminas) {   // varda ir pavarde inicializuoja Zmogus
    skaiciuotiGalutinius();
}

Studentas::Studentas(std::istream& is) : Zmogus(), egzaminas_(0), galVid_(0), galMed_(0) {
    readStudent(is);
}

Studentas::~Studentas() {
    nd_.clear();
}

// KOPIJAVIMO KONSTRUKTORIUS: kuria NAUJA objekta, kuris yra kito objekto kopija.
// Iskvieciamas pvz.: Studentas B = A;  Studentas B(A);  vector.push_back(A);
Studentas::Studentas(const Studentas& kitas)
    : Zmogus(kitas),               // vardas ir pavarde nukopijuojami Zmogus kopijavimo konstruktoriumi
      nd_(kitas.nd_),
      egzaminas_(kitas.egzaminas_), galVid_(kitas.galVid_), galMed_(kitas.galMed_) { }

// KOPIJAVIMO PRISKYRIMO OPERATORIUS: JAU ESAMAM objektui priskiria kito objekto reiksmes.
// Iskvieciamas pvz.: B = A;
Studentas& Studentas::operator=(const Studentas& kitas) {
    if (this != &kitas) {          // apsauga nuo priskyrimo sau (A = A)
        Zmogus::operator=(kitas);  // vardas ir pavarde priskiriami Zmogus operatoriumi
        nd_ = kitas.nd_;
        egzaminas_ = kitas.egzaminas_;
        galVid_ = kitas.galVid_;
        galMed_ = kitas.galMed_;
    }
    return *this;                  // grazinamas pats objektas, kad veiktu C = B = A;
}
void Studentas::skaiciuotiGalutinius() {
    galVid_ = vidurkis(nd_, egzaminas_);
    galMed_ = mediana(nd_, egzaminas_);
}
std::istream& Studentas::readStudent(std::istream& is) {
    nd_.clear();
    if (!(is >> vardas_ >> pavarde_)) {
        return is;
    }

    std::vector<int> pazymiai;
    int paz;
    while (is >> paz) {
        pazymiai.push_back(paz);
    }

    if (pazymiai.empty()) {          
        is.setstate(std::ios::failbit);
        return is;
    }
    if (is.eof()) {                  
        is.clear(std::ios::eofbit);
    }

    egzaminas_ = pazymiai.back();
    pazymiai.pop_back();
    nd_ = pazymiai;
    skaiciuotiGalutinius();
    return is;
}
// IVESTIES OPERATORIUS: cin >> studentas;  failas >> studentas;
// Nuskaito viena eilute: vardas pavarde nd1 nd2 ... egzaminas
// Tuscios eilutes praleidziamos (pvz. likes Enter po meniu pasirinkimo).
std::istream& operator>>(std::istream& is, Studentas& s) {
    std::string eilute;
    while (std::getline(is, eilute)) {
        if (eilute.find_first_not_of(" \t\r") != std::string::npos) {
            break;                 // radome netuscia eilute
        }
    }
    if (eilute.find_first_not_of(" \t\r") == std::string::npos) {
        is.setstate(std::ios::failbit);   // daugiau eiluciu nera
        return is;
    }
    std::istringstream ss(eilute);
    if (!s.readStudent(ss)) {
        is.setstate(std::ios::failbit);   // eilute netinkama (pvz. bruksniai)
    }
    return is;
}

// ISVESTIES OPERATORIUS: cout << studentas;  failas << studentas;
// Isveda: vardas, pavarde, galutinis (vid.), galutinis (med.)
std::ostream& operator<<(std::ostream& os, const Studentas& s) {
    std::ios::fmtflags senas_formatas = os.flags();   // issaugom srauto nustatymus,
    std::streamsize senas_tikslumas = os.precision();  // kad ju nepakeistume kitiems
    os << std::left << std::setw(20) << s.vardas_
       << std::setw(20) << s.pavarde_
       << std::fixed << std::setprecision(2)
       << std::setw(18) << s.galVid_
       << std::setw(18) << s.galMed_;
    os.flags(senas_formatas);
    os.precision(senas_tikslumas);
    return os;
}

// Zmogus grynai virtualaus metodo realizacija Studentui
void Studentas::spausdinti(std::ostream& os) const {
    os << *this;
}

bool palygintiPagalPazymi(const Studentas& a, const Studentas& b) {
    return a.galVid() < b.galVid();
}

bool palygintiPagalVarda(const Studentas& a, const Studentas& b) {
    return a.vardas() < b.vardas();
}

bool palygintiPagalPavarde(const Studentas& a, const Studentas& b) {
    return a.pavarde() < b.pavarde();
}
