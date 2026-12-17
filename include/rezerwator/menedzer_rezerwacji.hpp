#pragma once

#include <memory>
#include <string>
#include <vector>

#include "rezerwator/przedzial_czasu.hpp"
#include "rezerwator/rezerwacja.hpp"
#include "rezerwator/zasob.hpp"

namespace rezerwator {

// Przechowuje katalog sprzętu i rezerwacje oraz pilnuje, żeby jeden zasób
// nie był zarezerwowany przez dwie osoby w tym samym czasie.
// Pracuje wyłącznie na interfejsie Zasob, nie zna konkretnych rodzajów sprzętu.
class MenedzerRezerwacji {
public:
    // Menedżer przejmuje na własność zasób. Rzuca NiepoprawneDane (nullptr lub zduplikowane id).
    void dodajZasob(std::unique_ptr<Zasob> zasob);

    // Rzuca NieznanyZasob.
    const Zasob& zasob(const std::string& id) const;

    // Wszystkie zasoby w kolejności dodania.
    std::vector<const Zasob*> zasoby() const;

    // Zwraca numer nowej rezerwacji.
    // Rzuca: NieznanyZasob, NiepoprawneDane (np. pusta osoba), KonfliktTerminow.
    int zarezerwuj(const std::string& zasobId, const std::string& osoba, const PrzedzialCzasu& przedzial);

    // Rzuca NieznanaRezerwacja albo NiepoprawneDane (już anulowana).
    void anuluj(int idRezerwacji);

    // Czy zasób jest wolny w całym przedziale. Rzuca NieznanyZasob.
    bool czyDostepny(const std::string& zasobId, const PrzedzialCzasu& przedzial) const;

    // Aktywne rezerwacje zasobu, posortowane po początku. Rzuca NieznanyZasob.
    std::vector<const Rezerwacja*> rezerwacjeZasobu(const std::string& zasobId) const;

private:
    // Pierwsza aktywna rezerwacja zasobu nachodząca na przedział albo nullptr.
    const Rezerwacja* znajdzKolizje(const std::string& zasobId, const PrzedzialCzasu& przedzial) const;

    std::vector<std::unique_ptr<Zasob>> zasoby_;
    std::vector<Rezerwacja> rezerwacje_;
    int nastepneId_ = 1;
};

}  // namespace rezerwator
