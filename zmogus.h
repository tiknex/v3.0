#pragma once
#include <iostream>
#include <string>

class Zmogus {
protected:
    std::string vardas_;
    std::string pavarde_;

public:
    Zmogus();
    Zmogus(const std::string& vardas, const std::string& pavarde);
    virtual ~Zmogus();                          
    Zmogus(const Zmogus& kitas);                
    Zmogus& operator=(const Zmogus& kitas);     
    inline const std::string& vardas() const { return vardas_; }
    inline const std::string& pavarde() const { return pavarde_; }
    virtual void spausdinti(std::ostream& os) const = 0;
};
