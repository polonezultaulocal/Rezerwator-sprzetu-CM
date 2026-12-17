#pragma once

#include <string>

#include "rezerwator/zasob.hpp"

namespace rezerwator {

// Konkretne rodzaje sprzętu redakcji filmowej / foto. Każdy dodaje własne parametry.

class Kamera : public Zasob {
public:
    // Rzuca NiepoprawneDane, gdy mocowanie lub rozdzielczość są puste.
    Kamera(std::string id, std::string nazwa, std::string mocowanie, std::string rozdzielczosc);

    const std::string& mocowanie() const { return mocowanie_; }
    const std::string& rozdzielczosc() const { return rozdzielczosc_; }

    std::string kategoria() const override { return "Kamera"; }
    std::string opis() const override;

private:
    std::string mocowanie_;
    std::string rozdzielczosc_;
};

class Obiektyw : public Zasob {
public:
    // Rzuca NiepoprawneDane, gdy mocowanie jest puste albo nie zachodzi 0 < min <= max.
    Obiektyw(std::string id, std::string nazwa, std::string mocowanie, int ogniskowaMinMm,
             int ogniskowaMaxMm);

    const std::string& mocowanie() const { return mocowanie_; }
    int ogniskowaMinMm() const { return ogniskowaMinMm_; }
    int ogniskowaMaxMm() const { return ogniskowaMaxMm_; }

    std::string kategoria() const override { return "Obiektyw"; }
    std::string opis() const override;

private:
    std::string mocowanie_;
    int ogniskowaMinMm_;
    int ogniskowaMaxMm_;
};

class Oswietlenie : public Zasob {
public:
    // Rzuca NiepoprawneDane, gdy moc nie jest dodatnia.
    Oswietlenie(std::string id, std::string nazwa, int mocW);

    int mocW() const { return mocW_; }

    std::string kategoria() const override { return "Oswietlenie"; }
    std::string opis() const override;

private:
    int mocW_;
};

class Mikrofon : public Zasob {
public:
    // Rzuca NiepoprawneDane, gdy typ jest pusty.
    Mikrofon(std::string id, std::string nazwa, std::string typ);

    const std::string& typ() const { return typ_; }

    std::string kategoria() const override { return "Mikrofon"; }
    std::string opis() const override;

private:
    std::string typ_;
};

}  // namespace rezerwator
