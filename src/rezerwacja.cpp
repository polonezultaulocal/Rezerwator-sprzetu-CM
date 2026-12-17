#include "rezerwator/rezerwacja.hpp"

#include <utility>

#include "rezerwator/wyjatki.hpp"

namespace rezerwator {

Rezerwacja::Rezerwacja(int id, std::string zasobId, std::string osoba, PrzedzialCzasu przedzial)
    : id_{id}, zasobId_{std::move(zasobId)}, osoba_{std::move(osoba)}, przedzial_{przedzial}
{
    if (zasobId_.empty()) {
        throw NiepoprawneDane("rezerwacja wymaga id zasobu");
    }
    if (osoba_.empty()) {
        throw NiepoprawneDane("rezerwacja wymaga osoby");
    }
}

void Rezerwacja::anuluj()
{
    if (!aktywna_) {
        throw NiepoprawneDane("rezerwacja nr " + std::to_string(id_) + " jest juz anulowana");
    }
    aktywna_ = false;
}

std::string Rezerwacja::opis() const
{
    return "#" + std::to_string(id_) + " [" + zasobId_ + "] " + osoba_ + " (" + przedzial_.opis() + ")" +
           (aktywna_ ? "" : " ANULOWANA");
}

}  // namespace rezerwator
