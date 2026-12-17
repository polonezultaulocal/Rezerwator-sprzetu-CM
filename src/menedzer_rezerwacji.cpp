#include "rezerwator/menedzer_rezerwacji.hpp"

#include <algorithm>
#include <utility>

#include "rezerwator/wyjatki.hpp"

namespace rezerwator {

void MenedzerRezerwacji::dodajZasob(std::unique_ptr<Zasob> zasob)
{
    if (!zasob) {
        throw NiepoprawneDane("brak zasobu");
    }
    const auto jest = std::ranges::any_of(
        zasoby_, [&](const auto& z) { return z->id() == zasob->id(); });
    if (jest) {
        throw NiepoprawneDane("zasob o id " + zasob->id() + " juz istnieje");
    }
    zasoby_.push_back(std::move(zasob));
}

const Zasob& MenedzerRezerwacji::zasob(const std::string& id) const
{
    const auto it = std::ranges::find_if(zasoby_, [&](const auto& z) { return z->id() == id; });
    if (it == zasoby_.end()) {
        throw NieznanyZasob(id);
    }
    return **it;
}

std::vector<const Zasob*> MenedzerRezerwacji::zasoby() const
{
    std::vector<const Zasob*> wynik;
    wynik.reserve(zasoby_.size());
    for (const auto& z : zasoby_) {
        wynik.push_back(z.get());
    }
    return wynik;
}

int MenedzerRezerwacji::zarezerwuj(const std::string& zasobId, const std::string& osoba,
                                   const PrzedzialCzasu& przedzial)
{
    zasob(zasobId);  // rzuca NieznanyZasob

    // Walidacja danych (np. pusta osoba) zanim zużyjemy numer rezerwacji.
    Rezerwacja nowa{nastepneId_, zasobId, osoba, przedzial};

    if (const Rezerwacja* kolizja = znajdzKolizje(zasobId, przedzial)) {
        throw KonfliktTerminow(kolizja->id());
    }
    rezerwacje_.push_back(std::move(nowa));
    return nastepneId_++;
}

void MenedzerRezerwacji::anuluj(int idRezerwacji)
{
    const auto it = std::ranges::find_if(
        rezerwacje_, [&](const Rezerwacja& r) { return r.id() == idRezerwacji; });
    if (it == rezerwacje_.end()) {
        throw NieznanaRezerwacja(idRezerwacji);
    }
    it->anuluj();
}

bool MenedzerRezerwacji::czyDostepny(const std::string& zasobId, const PrzedzialCzasu& przedzial) const
{
    zasob(zasobId);  // rzuca NieznanyZasob
    return znajdzKolizje(zasobId, przedzial) == nullptr;
}

std::vector<const Rezerwacja*> MenedzerRezerwacji::rezerwacjeZasobu(const std::string& zasobId) const
{
    zasob(zasobId);  // rzuca NieznanyZasob
    std::vector<const Rezerwacja*> wynik;
    for (const auto& r : rezerwacje_) {
        if (r.aktywna() && r.zasobId() == zasobId) {
            wynik.push_back(&r);
        }
    }
    std::ranges::sort(wynik, [](const Rezerwacja* a, const Rezerwacja* b) {
        return a->przedzial().poczatek() < b->przedzial().poczatek();
    });
    return wynik;
}

const Rezerwacja* MenedzerRezerwacji::znajdzKolizje(const std::string& zasobId,
                                                    const PrzedzialCzasu& przedzial) const
{
    for (const auto& r : rezerwacje_) {
        if (r.aktywna() && r.zasobId() == zasobId && r.przedzial().nachodziNa(przedzial)) {
            return &r;
        }
    }
    return nullptr;
}

}  // namespace rezerwator
