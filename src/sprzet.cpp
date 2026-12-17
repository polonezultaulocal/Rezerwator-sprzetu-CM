#include "rezerwator/sprzet.hpp"

#include <utility>

#include "rezerwator/wyjatki.hpp"

namespace rezerwator {

// ---------- Kamera ----------

Kamera::Kamera(std::string id, std::string nazwa, std::string mocowanie, std::string rozdzielczosc)
    : Zasob{std::move(id), std::move(nazwa)},
      mocowanie_{std::move(mocowanie)},
      rozdzielczosc_{std::move(rozdzielczosc)}
{
    if (mocowanie_.empty() || rozdzielczosc_.empty()) {
        throw NiepoprawneDane("kamera wymaga mocowania i rozdzielczosci");
    }
}

std::string Kamera::opis() const
{
    return Zasob::opis() + " (mocowanie " + mocowanie_ + ", " + rozdzielczosc_ + ")";
}

// ---------- Obiektyw ----------

Obiektyw::Obiektyw(std::string id, std::string nazwa, std::string mocowanie, int ogniskowaMinMm,
                   int ogniskowaMaxMm)
    : Zasob{std::move(id), std::move(nazwa)},
      mocowanie_{std::move(mocowanie)},
      ogniskowaMinMm_{ogniskowaMinMm},
      ogniskowaMaxMm_{ogniskowaMaxMm}
{
    if (mocowanie_.empty()) {
        throw NiepoprawneDane("obiektyw wymaga mocowania");
    }
    if (ogniskowaMinMm_ <= 0 || ogniskowaMaxMm_ < ogniskowaMinMm_) {
        throw NiepoprawneDane("niepoprawny zakres ogniskowych obiektywu");
    }
}

std::string Obiektyw::opis() const
{
    std::string zakres = std::to_string(ogniskowaMinMm_);
    if (ogniskowaMaxMm_ != ogniskowaMinMm_) {
        zakres += "-" + std::to_string(ogniskowaMaxMm_);
    }
    return Zasob::opis() + " (mocowanie " + mocowanie_ + ", " + zakres + " mm)";
}

// ---------- Oswietlenie ----------

Oswietlenie::Oswietlenie(std::string id, std::string nazwa, int mocW)
    : Zasob{std::move(id), std::move(nazwa)}, mocW_{mocW}
{
    if (mocW_ <= 0) {
        throw NiepoprawneDane("moc oswietlenia musi byc dodatnia");
    }
}

std::string Oswietlenie::opis() const
{
    return Zasob::opis() + " (" + std::to_string(mocW_) + " W)";
}

// ---------- Mikrofon ----------

Mikrofon::Mikrofon(std::string id, std::string nazwa, std::string typ)
    : Zasob{std::move(id), std::move(nazwa)}, typ_{std::move(typ)}
{
    if (typ_.empty()) {
        throw NiepoprawneDane("mikrofon wymaga okreslenia typu");
    }
}

std::string Mikrofon::opis() const
{
    return Zasob::opis() + " (" + typ_ + ")";
}

}  // namespace rezerwator
