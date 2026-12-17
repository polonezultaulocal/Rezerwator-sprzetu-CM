#pragma once

#include <chrono>
#include <string>

namespace rezerwator {

// Moment w czasie (UTC, dokładność do minuty w praktyce).
using Czas = std::chrono::system_clock::time_point;

// Tworzy moment czasu z daty i godziny. Rzuca NiepoprawneDane dla nieistniejącej daty/godziny.
Czas utworzCzas(int rok, unsigned miesiac, unsigned dzien, int godzina = 0, int minuta = 0);

// Parsuje datę "RRRR-MM-DD" i godzinę "GG:MM". Rzuca NiepoprawneDane przy złym formacie.
Czas parsujCzas(const std::string& data, const std::string& godzina);

// Formatuje jako "RRRR-MM-DD GG:MM".
std::string formatuj(Czas t);

}  // namespace rezerwator
