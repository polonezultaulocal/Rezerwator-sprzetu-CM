#pragma once

#include <string>

#include "rezerwator/czas.hpp"

namespace rezerwator {

// Przedział czasu [poczatek, koniec). Niezmiennik: koniec jest po początku.
// Przedziały stykające się końcem i początkiem (koniec == poczatek drugiego) NIE kolidują.
class PrzedzialCzasu {
public:
    // Rzuca NiepoprawnyPrzedzial, gdy koniec <= poczatek.
    PrzedzialCzasu(Czas poczatek, Czas koniec);

    Czas poczatek() const { return poczatek_; }
    Czas koniec() const { return koniec_; }

    bool nachodziNa(const PrzedzialCzasu& inny) const;

    // "RRRR-MM-DD GG:MM - RRRR-MM-DD GG:MM"
    std::string opis() const;

private:
    Czas poczatek_;
    Czas koniec_;
};

}  // namespace rezerwator
