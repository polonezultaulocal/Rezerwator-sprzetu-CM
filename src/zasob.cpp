#include "rezerwator/zasob.hpp"

#include <utility>

#include "rezerwator/wyjatki.hpp"

namespace rezerwator {

Zasob::Zasob(std::string id, std::string nazwa) : id_{std::move(id)}, nazwa_{std::move(nazwa)}
{
    if (id_.empty()) {
        throw NiepoprawneDane("id zasobu nie moze byc puste");
    }
    if (nazwa_.empty()) {
        throw NiepoprawneDane("nazwa zasobu nie moze byc pusta");
    }
}

std::string Zasob::opis() const
{
    return "[" + id_ + "] " + kategoria() + ": " + nazwa_;
}

}  // namespace rezerwator
