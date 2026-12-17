#pragma once

#include <string>

#include "rezerwator/przedzial_czasu.hpp"

namespace rezerwator {

// Pojedyncza rezerwacja jednego zasobu przez jedną osobę. Stan zmienia się tylko przez anuluj().
class Rezerwacja {
public:
    // Rzuca NiepoprawneDane, gdy zasobId lub osoba są puste.
    Rezerwacja(int id, std::string zasobId, std::string osoba, PrzedzialCzasu przedzial);

    int id() const { return id_; }
    const std::string& zasobId() const { return zasobId_; }
    const std::string& osoba() const { return osoba_; }
    const PrzedzialCzasu& przedzial() const { return przedzial_; }
    bool aktywna() const { return aktywna_; }

    // Rzuca NiepoprawneDane, gdy rezerwacja jest już anulowana.
    void anuluj();

    // "#3 [CAM-01] Jan (2026-12-14 09:00 - 2026-12-14 12:00)"
    std::string opis() const;

private:
    int id_;
    std::string zasobId_;
    std::string osoba_;
    PrzedzialCzasu przedzial_;
    bool aktywna_ = true;
};

}  // namespace rezerwator
