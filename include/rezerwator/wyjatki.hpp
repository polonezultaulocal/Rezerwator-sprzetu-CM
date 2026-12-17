#pragma once

#include <stdexcept>
#include <string>

namespace rezerwator {

// Bazowy wyjątek całej aplikacji – pozwala złapać każdy błąd domenowy jednym catch.
class BladRezerwacji : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Błędne dane wejściowe (pusta nazwa, zła data, ujemne parametry itp.).
class NiepoprawneDane : public BladRezerwacji {
public:
    using BladRezerwacji::BladRezerwacji;
};

// Przedział czasu, w którym koniec nie następuje po początku.
class NiepoprawnyPrzedzial : public NiepoprawneDane {
public:
    using NiepoprawneDane::NiepoprawneDane;
};

class NieznanyZasob : public BladRezerwacji {
public:
    explicit NieznanyZasob(const std::string& id) : BladRezerwacji("nieznany zasob " + id) {}
};

class NieznanaRezerwacja : public BladRezerwacji {
public:
    explicit NieznanaRezerwacja(int id) : BladRezerwacji("nieznana rezerwacja nr " + std::to_string(id)) {}
};

// Żądany termin koliduje z istniejącą, aktywną rezerwacją tego samego zasobu.
class KonfliktTerminow : public BladRezerwacji {
public:
    explicit KonfliktTerminow(int idKolidujacej)
        : BladRezerwacji("termin koliduje z rezerwacja nr " + std::to_string(idKolidujacej)),
          idKolidujacej_{idKolidujacej} {}

    int idKolidujacej() const { return idKolidujacej_; }

private:
    int idKolidujacej_;
};

}  // namespace rezerwator
