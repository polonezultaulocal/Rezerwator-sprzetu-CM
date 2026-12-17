#include "rezerwator/czas.hpp"

#include <iomanip>
#include <sstream>

#include "rezerwator/wyjatki.hpp"

namespace rezerwator {

Czas utworzCzas(int rok, unsigned miesiac, unsigned dzien, int godzina, int minuta)
{
    using namespace std::chrono;
    const year_month_day ymd{year{rok}, month{miesiac}, day{dzien}};
    if (!ymd.ok() || godzina < 0 || godzina > 23 || minuta < 0 || minuta > 59) {
        throw NiepoprawneDane("niepoprawna data lub godzina");
    }
    return sys_days{ymd} + hours{godzina} + minutes{minuta};
}

Czas parsujCzas(const std::string& data, const std::string& godzina)
{
    int rok = 0;
    unsigned miesiac = 0;
    unsigned dzien = 0;
    char c1 = 0;
    char c2 = 0;
    char extra = 0;
    std::istringstream d{data};
    if (!(d >> rok >> c1 >> miesiac >> c2 >> dzien) || c1 != '-' || c2 != '-' || (d >> extra)) {
        throw NiepoprawneDane("niepoprawny format daty (oczekiwano RRRR-MM-DD): " + data);
    }

    int g = 0;
    int m = 0;
    char dwukropek = 0;
    std::istringstream h{godzina};
    if (!(h >> g >> dwukropek >> m) || dwukropek != ':' || (h >> extra)) {
        throw NiepoprawneDane("niepoprawny format godziny (oczekiwano GG:MM): " + godzina);
    }
    return utworzCzas(rok, miesiac, dzien, g, m);
}

std::string formatuj(Czas t)
{
    using namespace std::chrono;
    const auto minuty = floor<minutes>(t);
    const auto dni = floor<days>(minuty);
    const year_month_day ymd{dni};
    const hh_mm_ss hms{minuty - dni};

    std::ostringstream out;
    out << std::setfill('0') << std::setw(4) << int(ymd.year()) << '-'
        << std::setw(2) << unsigned(ymd.month()) << '-'
        << std::setw(2) << unsigned(ymd.day()) << ' '
        << std::setw(2) << hms.hours().count() << ':'
        << std::setw(2) << hms.minutes().count();
    return out.str();
}

}  // namespace rezerwator
