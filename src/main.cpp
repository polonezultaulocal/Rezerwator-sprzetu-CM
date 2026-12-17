// Prosty program konsolowy (wersja robocza 0.1.0): katalog przykładowego sprzętu
// i polecenia czytane ze standardowego wejścia.
//
//   ZASOBY
//   REZERWUJ <id_zasobu> <osoba> <RRRR-MM-DD> <GG:MM> <RRRR-MM-DD> <GG:MM>
//   ANULUJ <numer_rezerwacji>
//   HARMONOGRAM <id_zasobu>
//   END (lub pusty wiersz)
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

#include "rezerwator/menedzer_rezerwacji.hpp"
#include "rezerwator/sprzet.hpp"
#include "rezerwator/wyjatki.hpp"

#ifndef REZERWATOR_WERSJA
#define REZERWATOR_WERSJA "dev"
#endif

namespace {

using namespace rezerwator;

void wypelnijKatalog(MenedzerRezerwacji& m)
{
    m.dodajZasob(std::make_unique<Kamera>("CAM-01", "Sony FX3", "E", "4K"));
    m.dodajZasob(std::make_unique<Kamera>("CAM-02", "Canon R5", "RF", "8K"));
    m.dodajZasob(std::make_unique<Obiektyw>("OBJ-01", "Sigma 24-70 f/2.8", "E", 24, 70));
    m.dodajZasob(std::make_unique<Obiektyw>("OBJ-02", "Samyang 35 f/1.4", "E", 35, 35));
    m.dodajZasob(std::make_unique<Oswietlenie>("LGT-01", "Aputure 300d", 300));
    m.dodajZasob(std::make_unique<Mikrofon>("MIC-01", "Rode NTG3", "shotgun"));
}

void obsluz(MenedzerRezerwacji& m, const std::string& polecenie, std::istringstream& in)
{
    if (polecenie == "ZASOBY") {
        for (const Zasob* z : m.zasoby()) {
            std::cout << z->opis() << '\n';  // wywołanie polimorficzne
        }
    } else if (polecenie == "REZERWUJ") {
        std::string id, osoba, d1, g1, d2, g2;
        if (!(in >> id >> osoba >> d1 >> g1 >> d2 >> g2)) {
            throw NiepoprawneDane("uzycie: REZERWUJ id osoba RRRR-MM-DD GG:MM RRRR-MM-DD GG:MM");
        }
        const PrzedzialCzasu przedzial{parsujCzas(d1, g1), parsujCzas(d2, g2)};
        const int numer = m.zarezerwuj(id, osoba, przedzial);  // przy bledzie nic nie wypisujemy
        std::cout << "zarezerwowano nr " << numer << '\n';
    } else if (polecenie == "ANULUJ") {
        int numer = 0;
        if (!(in >> numer)) {
            throw NiepoprawneDane("uzycie: ANULUJ numer");
        }
        m.anuluj(numer);
        std::cout << "anulowano nr " << numer << '\n';
    } else if (polecenie == "HARMONOGRAM") {
        std::string id;
        if (!(in >> id)) {
            throw NiepoprawneDane("uzycie: HARMONOGRAM id");
        }
        const auto lista = m.rezerwacjeZasobu(id);
        if (lista.empty()) {
            std::cout << "brak rezerwacji\n";
        }
        for (const Rezerwacja* r : lista) {
            std::cout << r->opis() << '\n';
        }
    } else {
        throw NiepoprawneDane("nieznane polecenie: " + polecenie);
    }
}

}  // namespace

int main(int argc, char** argv)
{
    if (argc > 1 && std::string{argv[1]} == "--wersja") {
        std::cout << "rezerwator " << REZERWATOR_WERSJA << '\n';
        return 0;
    }

    MenedzerRezerwacji menedzer;
    wypelnijKatalog(menedzer);

    std::string linia;
    while (std::getline(std::cin, linia)) {
        if (linia.find_first_not_of(" \t\r") == std::string::npos) {
            break;
        }
        std::istringstream in{linia};
        std::string polecenie;
        in >> polecenie;
        if (polecenie == "END") {
            break;
        }
        try {
            obsluz(menedzer, polecenie, in);
        } catch (const BladRezerwacji& e) {
            std::cout << "blad: " << e.what() << '\n';
        }
    }
}
