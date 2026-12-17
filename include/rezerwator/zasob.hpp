#pragma once

#include <string>

namespace rezerwator {

// Abstrakcyjny sprzęt lub wyposażenie, które można zarezerwować.
// Menedżer rezerwacji zna tylko ten interfejs, nie konkretne rodzaje sprzętu.
class Zasob {
public:
    // Rzuca NiepoprawneDane, gdy id lub nazwa są puste.
    Zasob(std::string id, std::string nazwa);
    virtual ~Zasob() = default;

    // Zasób jest polimorficzny, więc nie kopiujemy go przez wartość.
    Zasob(const Zasob&) = delete;
    Zasob& operator=(const Zasob&) = delete;

    const std::string& id() const { return id_; }
    const std::string& nazwa() const { return nazwa_; }

    // Rodzaj sprzętu, np. "Kamera".
    virtual std::string kategoria() const = 0;

    // Opis do wyświetlenia; klasy pochodne dopisują własne parametry.
    virtual std::string opis() const;

private:
    std::string id_;
    std::string nazwa_;
};

}  // namespace rezerwator
