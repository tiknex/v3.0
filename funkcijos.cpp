#include "funkcijos.h"

void generuoti_faila(int studentu_kiekis, string failo_pavadinimas){
    ofstream failas(failo_pavadinimas);
    if(!failas){
        cout<<"Nepavyko sukurti failo"<<endl;
        return;
    }
    failas<<left<<setw(20)<<"Vardas"<<setw(20)<<"Pavarde";
    for(int j = 1; j <= 15; j++){
        failas<<setw(6)<<"ND" + to_string(j);
    }
    failas<<"Egz."<<"\n";
    
    failas<<string(135, '-')<<"\n";
    for(int i = 1; i<=studentu_kiekis; i++){
        failas <<left<<setw(20)<<"Vardas" + to_string(i)<<setw(20)<<"Pavarde" + to_string(i);
        for(int j = 0; j < 15; j++){
            failas<<setw(6)<<rand() % 10 + 1;
        }
        failas<<rand() % 10 + 1<<"\n";
    }
    failas.close();
}

bool yra_vargsiukas(const Studentas& s){
    return s.galVid() < 5.0;
}

void strategija_3(list<Studentas>& studentai, list<Studentas>& vargsiukai){
    vargsiukai.clear();
    auto riba = stable_partition(studentai.begin(), studentai.end(),
                          [](const Studentas& s){ return !yra_vargsiukas(s); });
    vargsiukai.splice(vargsiukai.end(), studentai, riba, studentai.end());
}

void rusiuoti(vector<Studentas>& studentai, int budas){
    if(budas == 1)      sort(studentai.begin(), studentai.end(), palygintiPagalPazymi);
    else if(budas == 2) sort(studentai.begin(), studentai.end(), palygintiPagalVarda);
    else                sort(studentai.begin(), studentai.end(), palygintiPagalPavarde);
}

void rusiuoti(list<Studentas>& studentai, int budas){
    if(budas == 1)      studentai.sort(palygintiPagalPazymi);
    else if(budas == 2) studentai.sort(palygintiPagalVarda);
    else                studentai.sort(palygintiPagalPavarde);
}
string bibliotekos_info(){
    return "studentai.dll v3.0 (klases Zmogus, Studentas ir pagalbines funkcijos)";
}
string bibliotekos_info();