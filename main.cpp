#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <list>
#include <algorithm>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <type_traits>
#include "zmogus.h"
#include "studentas.h"
#include "funkcijos.h"
using namespace std;

int pasirinkti_strategija(){
    int strategija;
    cout<<"kokia dalijimo strategija naudoti?"<<endl;
    cout<<"1 - kopijuoti i du naujus konteinerius (vargsiukai ir kietiakiai)"<<endl;
    cout<<"2 - perkelti vargsiukus i nauja konteineri ir trinti po viena"<<endl;
    cout<<"3 - 2 strategija su efektyviais algoritmais (stable_partition)"<<endl;
    cin>>strategija;
    if(strategija < 1 || strategija > 3){
        strategija = 3;
    }
    return strategija;
}
// Parodo, kad veikia visi "Rule of three" metodai ir operatoriai >> bei <<
void rule_of_three_demo(){
    cout<<"\n=== Ivesties operatorius >> (is teksto, kaip is failo eilutes) ==="<<endl;
    istringstream eilute("Jonas Jonaitis 8 9 7 10 9");
    Studentas A;
    eilute >> A;
    cout<<"A: "<<A<<" adresas: "<<&A<<endl;

    cout<<"\n=== Kopijavimo konstruktorius: Studentas B(A) ==="<<endl;
    Studentas B(A);
    cout<<"B: "<<B<<" adresas: "<<&B<<endl;

    cout<<"\n=== Kopijavimo priskyrimo operatorius: C = A ==="<<endl;
    Studentas C(string("Petras"), string("Petraitis"), vector<int>{4, 5, 3}, 4);
    cout<<"C pries: "<<C<<" adresas: "<<&C<<endl;
    C = A;
    cout<<"C po:    "<<C<<" adresas: "<<&C<<endl;

    cout<<"\n=== Priskyrimas sau: A = A (neturi sugadinti duomenu) ==="<<endl;
    Studentas& A_nuoroda = A;
    A = A_nuoroda;
    cout<<"A: "<<A<<endl;

    cout<<"\n=== Isvesties operatorius << i faila (demo.txt) ==="<<endl;
    ofstream failas("demo.txt");
    failas<<A<<"\n"<<B<<"\n"<<C<<"\n";
    failas.close();
    cout<<"A, B ir C issaugoti i faila demo.txt"<<endl;

    cout<<"\nDuomenys sutampa, bet adresai skirtingi - tai trys atskiri objektai."<<endl;
    cout<<"Iseinant is sios funkcijos, A, B ir C sunaikinami - iskvieciamas destruktorius."<<endl;
}

// Parodo, kad Zmogus yra abstrakti klase, o Studentas - is jos isvestine klase
void zmogus_demo(){
    cout<<"\n=== Ar Zmogus yra abstrakti klase? ==="<<endl;
    cout<<"is_abstract<Zmogus>:    "<<(is_abstract<Zmogus>::value ? "taip" : "ne")<<endl;
    cout<<"is_abstract<Studentas>: "<<(is_abstract<Studentas>::value ? "taip" : "ne")<<endl;

    // Zmogus zmogus;   // <- atkomentavus sia eilute programa NESUSIKOMPILIUOS:
                   //    "cannot declare variable 'zmogus' to be of abstract type 'Zmogus'"
    cout<<"Zmogus objekto sukurti negalima (eilute 'Zmogus zmogus;' main.cpp faile meta kompiliavimo klaida)."<<endl;

    cout<<"\n=== Studentas yra Zmogus (paveldejimas) ==="<<endl;
    Studentas A(string("Jonas"), string("Jonaitis"), vector<int>{8, 9, 7, 10}, 9);
    Zmogus* z = &A;                // rodykle i bazine klase gali rodyti i Studenta
    cout<<"Per Zmogus rodykle: vardas = "<<z->vardas()<<", pavarde = "<<z->pavarde()<<endl;
    cout<<"z->spausdinti(): ";
    z->spausdinti(cout);           // iskvieciama Studentas::spausdinti (virtualus metodas)
    cout<<endl;

    cout<<"\n=== Triju metodu taisykle veikia ir su paveldejimu ==="<<endl;
    Studentas B(A);                // kopijavimo konstruktorius (kartu kopijuojamas ir Zmogus)
    cout<<"B(A): "<<B<<" adresas: "<<&B<<endl;
    Studentas C;
    C = A;                         // priskyrimo operatorius (kartu priskiriamas ir Zmogus)
    cout<<"C = A: "<<C<<" adresas: "<<&C<<endl;
    cout<<"A:     "<<A<<" adresas: "<<&A<<endl;
}

template <typename Konteineris>
void programa(string konteinerio_pavadinimas){
    Konteineris studentai;
    int pasirinkimas;

    while(true){
    cout<<"Naudojamas konteineris: "<<konteinerio_pavadinimas<<endl;
    cout<<endl;
    cout<<"1 - Pridet studenta"<<endl;
    cout<<"2 - Rodyti studentu lentele"<<endl;
    cout<<"3 - Baigti programa"<<endl;
    cout<<"4 - Sugeneruoti faila"<<endl;
    cout<<"5 - Nuskaityti duomenis is failo"<<endl;
    cout<<"6 - Padalinti faila i vargsiukus ir kietiakius"<<endl;
    cout<<"7 - Nuskaityti is failo ir isvesti galutini pazymi"<<endl;
    cout<<"8 - Testuoti kelis kartus ir apskaiciuoti laiku vidurki"<<endl;
    cout<<"9 - Rule of three ir ivesties/isvesties operatoriu demonstracija"<<endl;
    cout<<"10 - Abstrakcios klases Zmogus demonstracija"<<endl;
    cout<<"Pasirinkite veiksma: ";
    cin>>pasirinkimas;

    if(cin.fail()){                         //apsaugo nuo netinkamos iv
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout<<"Netinkama ivestis, iveskite skaiciu."<<endl;
        continue;
    }

    if(pasirinkimas == 1){
        int budas_ivesti;
        cout<<"kaip ivesti studenta? 1 - ranka, 2 - automatiskai (atsitiktiniai pazymiai)"<<endl;
        cin>>budas_ivesti;
        Studentas A;
    if (budas_ivesti == 1) {
        cout<<"iveskite vienoje eiluteje: vardas pavarde nd1 nd2 ... egzaminas"<<endl;
        cout<<"(pvz.: Jonas Jonaitis 8 9 7 10 9)"<<endl;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');   // isvalom likusi Enter
        if(!(cin >> A)){                                        // perdengtas ivesties operatorius >>
            cin.clear();
            cout<<"Netinkama ivestis, studentas nepridetas."<<endl;
            continue;
        }
    } else {
        string vardas, pavarde;
        int kiekis_nd;
        vector<int> nd;
        cout<<"iveskite studento varda"<<endl;
        cin>>vardas;
        cout<<"iveskite studento pavarde"<<endl;
        cin>>pavarde;
        cout << "kiek nd pazymiu norite sugeneruoti?" << endl;
        cin >> kiekis_nd;
        for (int j = 0; j < kiekis_nd; j++) {
            nd.push_back(rand() % 10 + 1);
        }
        int egz = rand() % 10 + 1;
        A = Studentas(vardas, pavarde, nd, egz);                // kopijavimo priskyrimo operatorius
    }
    studentai.push_back(A);
    cout<<"studentas pridetas"<<endl;
    cout<<"Studento objekto adresas atmintyje: "<<&studentai.back()<<endl;

    } else if(pasirinkimas == 2){
        rusiuoti(studentai, 3);   // 3 - pagal pavarde
    if((int)studentai.size() > 100){
        cout<<"Per daug duomenu rodyti ekrane ("<<studentai.size()<<" studentu)."<<endl;
        cout<<"Rezultatai bus issaugoti i faila."<<endl;
        rasyti_i_faila_pagal_pavarde(studentai, "rezultatai.txt");
    } else {
    cout<<left<<setw(20)<<"Vardas"<<setw(20)<<"Pavarde"<<setw(18)<<"Galutinis(vid.)"<<setw(18)<<"Galutinis(med.)"<<"Adresas"<<endl;
    cout<<string(95, '-')<<endl;
    for(auto& s : studentai){
        cout<<s<<&s<<endl;         // perdengtas isvesties operatorius << ir objekto adresas
    }
    }

    } else if(pasirinkimas == 3){
        break;
    } else if(pasirinkimas == 4){
        int failu_kiekis;
        cout<<"kiek failu norite sukurti?"<<endl;  
        cin>>failu_kiekis;
        for(int i = 0; i<failu_kiekis; i++){
            int studentu_kiekis;
            string failo_pavadinimas;
            cout<<"kiek studentu norite, kad butu "<<i+1<<" faile"<<endl;
            cin>>studentu_kiekis;
            cout<<"iveskite failo pavadinima (su .txt)"<<endl;
            cin>>failo_pavadinimas;
            auto pradzia = chrono::high_resolution_clock::now();
            generuoti_faila(studentu_kiekis, failo_pavadinimas);
            auto pabaiga = chrono::high_resolution_clock::now();
            chrono::duration<double> laikas = pabaiga - pradzia;
            cout<<"failas "<<failo_pavadinimas<<" sukurtas per "<<laikas.count()<<" s"<<endl;
        }

    }
    
    else if(pasirinkimas == 5){
        string failo_pavadinimas;
        cout<<"iveskite failo pavadinima (pvz. kursiokai.txt): "<<endl;
        cin>>failo_pavadinimas;
        nuskaityti_is_failo(studentai, failo_pavadinimas);
        cout<<"Duomenys nuskaityti is failo, ivesta studentu: "<<studentai.size()<<endl;
     } else if(pasirinkimas == 6){
    string failo_pavadinimas;
    cout<<"iveskite sugeneruoto failo pavadinima (pvz. studentai1000.txt): "<<endl;
    cin>>failo_pavadinimas;
 
    int budas;
    cout<<"kaip rusiuoti rezultatus? 1 - pagal pazymi (didejancia tvarka), 2 - pagal varda"<<endl;
    cin>>budas;
 
    int strategija = pasirinkti_strategija();
 
    Konteineris vargsiukai;
    Konteineris kietiakiai;
 
    auto t1 = chrono::high_resolution_clock::now();
    nuskaityti_is_failo(studentai, failo_pavadinimas);
    auto t2 = chrono::high_resolution_clock::now();
    if(studentai.empty()){
        cout<<"Faile nera studentu."<<endl; 
        continue;
    }
    size_t viso = studentai.size();
 
    // kiet - konteineris, kuriame po padalinimo yra kietiakiai
    Konteineris& kiet = padalinti(strategija, studentai, vargsiukai, kietiakiai);
    auto t3 = chrono::high_resolution_clock::now();
    
    rusiuoti(vargsiukai, budas);
    rusiuoti(kiet, budas);
    auto t4 = chrono::high_resolution_clock::now();
 
    rasyti_i_faila_pagal_pazymi(vargsiukai, "vargsiukai.txt");
    rasyti_i_faila_pagal_pazymi(kiet, "kietiakiai.txt");
    auto t5 = chrono::high_resolution_clock::now();
 
    chrono::duration<double> nuskaitymas = t2 - t1;
    chrono::duration<double> padalinimas = t3 - t2;
    chrono::duration<double> rusiavimas = t4 - t3;
    chrono::duration<double> isvedimas = t5 - t4;
 
    cout<<"Studentu: "<<viso
        <<" (vargsiukai: "<<vargsiukai.size()
        <<", kietiakiai: "<<kiet.size()<<")"
        <<", strategija: "<<strategija<<endl;
    cout<<"Nuskaitymas is failo:     "<<nuskaitymas.count()<<" s"<<endl;
    cout<<"Padalinimas i 2 grupes:   "<<padalinimas.count()<<" s"<<endl;
    cout<<"Rusiavimas:               "<<rusiavimas.count()<<" s"<<endl;
    cout<<"Isvedimas i 2 failus:     "<<isvedimas.count()<<" s"<<endl;
    cout<<"Rezultatai: vargsiukai.txt ir kietiakiai.txt"<<endl;
    } else if (pasirinkimas == 7){
        cout<<"Koks failo pavadinimas?"<<endl;
        string failo_pavadinimas;
        cin>>failo_pavadinimas;
    nuskaityti_is_failo(studentai, failo_pavadinimas);
    rasyti_i_faila_pagal_pazymi(studentai, "galutinis.txt");
    cout<<"Galutiniai balai issaugoti i faila galutinis.txt"<<endl;
        } else if (pasirinkimas == 8){
        string failo_pavadinimas;
        cout<<"iveskite sugeneruoto failo pavadinima (pvz. studentai1000.txt): "<<endl;
        cin>>failo_pavadinimas;
        int kartai;
        cout<<"kiek kartu kartoti testa?"<<endl;
        cin>>kartai;
        int budas;
        cout<<"kaip rusiuoti rezultatus? 1 - pagal pazymi (didejancia tvarka), 2 - pagal varda"<<endl;
        cin>>budas;
        int strategija = pasirinkti_strategija();

        double suma_nuskaitymas = 0;
        double suma_padalinimas = 0;
        double suma_rusiavimas = 0;
        double suma_isvedimas = 0;
        size_t viso = 0;

        for(int k = 0; k < kartai; k++){
            Konteineris vargsiukai;
            Konteineris kietiakiai;

            auto t1 = chrono::high_resolution_clock::now();
            nuskaityti_is_failo(studentai, failo_pavadinimas);
            auto t2 = chrono::high_resolution_clock::now();
            viso = studentai.size();
            Konteineris& kiet = padalinti(strategija, studentai, vargsiukai, kietiakiai);
            auto t3 = chrono::high_resolution_clock::now();
            rusiuoti(vargsiukai, budas);
            rusiuoti(kiet, budas);
            auto t4 = chrono::high_resolution_clock::now();
            rasyti_i_faila_pagal_pazymi(vargsiukai, "vargsiukai.txt");
            rasyti_i_faila_pagal_pazymi(kiet, "kietiakiai.txt");
            auto t5 = chrono::high_resolution_clock::now();

            suma_nuskaitymas += chrono::duration<double>(t2 - t1).count();
            suma_padalinimas += chrono::duration<double>(t3 - t2).count();
            suma_rusiavimas  += chrono::duration<double>(t4 - t3).count();
            suma_isvedimas   += chrono::duration<double>(t5 - t4).count();

            cout<<k + 1<<" testas baigtas"<<endl;
        }

        if(viso == 0){
            cout<<"Faile nera studentu."<<endl;
            continue;
        }

        cout<<"Failas: "<<failo_pavadinimas<<", studentu: "<<viso
            <<", konteineris: "<<konteinerio_pavadinimas
            <<", strategija: "<<strategija<<", testu: "<<kartai<<endl;
        cout<<"Vidutiniai laikai:"<<endl;
        cout<<"Nuskaitymas is failo:     "<<suma_nuskaitymas / kartai<<" s"<<endl;
        cout<<"Padalinimas i 2 grupes:   "<<suma_padalinimas / kartai<<" s"<<endl;
        cout<<"Rusiavimas:               "<<suma_rusiavimas / kartai<<" s"<<endl;
        cout<<"Isvedimas i 2 failus:     "<<suma_isvedimas / kartai<<" s"<<endl;

    } else if (pasirinkimas == 9){
        rule_of_three_demo();
    } else if (pasirinkimas == 10){
        zmogus_demo();
    } else {
        cout<<"neteisingas pasirinkimas, bandykite dar karta."<<endl;
    }
    
    }

}

int main() {
    srand(time(0));

    int konteineris;
    cout<<"Pasirinkite konteineri: 1 - vector, 2 - list"<<endl;
    cin>>konteineris;

    if(konteineris == 2){
        programa<list<Studentas>>("list");
    } else {
        programa<vector<Studentas>>("vector");
    }
}