#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "zmogus.h"

// Studentas - ISVESTINE (derived) klase is Zmogus.
// Vardas ir pavarde paveldimi is Zmogus, o cia pridedami tik studento duomenys.
class Studentas : public Zmogus {
private:
    std::vector<int> nd_;
    int egzaminas_;
    double galVid_; 
    double galMed_;

    void skaiciuotiGalutinius(); 

public:
    Studentas();                                        
    Studentas(const std::string& vardas, const std::string& pavarde,
              const std::vector<int>& nd, int egzaminas); 
    Studentas(std::istream& is);                        
    ~Studentas();                                   

    // "Rule of three": jei klase turi destruktoriu, ji turi tureti ir siuos du metodus
    Studentas(const Studentas& kitas);               // kopijavimo konstruktorius
    Studentas& operator=(const Studentas& kitas);    // kopijavimo priskyrimo operatorius

    // Perdengti ivesties ir isvesties operatoriai
    friend std::istream& operator>>(std::istream& is, Studentas& s);
    friend std::ostream& operator<<(std::ostream& os, const Studentas& s);

    inline const std::vector<int>& nd() const { return nd_; }
    inline int egzaminas() const { return egzaminas_; }
    inline double galVid() const { return galVid_; }
    inline double galMed() const { return galMed_; }

    std::istream& readStudent(std::istream& is);

    // Realizuojamas Zmogus grynai virtualus metodas.
    // Todel Studentas NEBERA abstrakti klase ir jo objektus kurti galima.
    void spausdinti(std::ostream& os) const override;
};
bool palygintiPagalPazymi(const Studentas& a, const Studentas& b);
bool palygintiPagalVarda(const Studentas& a, const Studentas& b);
bool palygintiPagalPavarde(const Studentas& a, const Studentas& b);
