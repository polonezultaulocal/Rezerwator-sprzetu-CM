#include "rezerwator/przedzial_czasu.hpp"

#include "rezerwator/wyjatki.hpp"

namespace rezerwator {

PrzedzialCzasu::PrzedzialCzasu(Czas poczatek, Czas koniec) : poczatek_{poczatek}, koniec_{koniec}
{
    if (koniec_ <= poczatek_) {
        throw NiepoprawnyPrzedzial("koniec przedzialu musi byc pozniej niz poczatek");
    }
}

bool PrzedzialCzasu::nachodziNa(const PrzedzialCzasu& inny) const
{
    return poczatek_ < inny.koniec_ && inny.poczatek_ < koniec_;
}

std::string PrzedzialCzasu::opis() const
{
    return formatuj(poczatek_) + " - " + formatuj(koniec_);
}

}  // namespace rezerwator
