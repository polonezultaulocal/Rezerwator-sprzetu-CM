#include <gtest/gtest.h>

#include "rezerwator/rezerwacja.hpp"
#include "rezerwator/wyjatki.hpp"

using namespace rezerwator;

namespace {
PrzedzialCzasu przedzial()
{
    return PrzedzialCzasu{utworzCzas(2026, 12, 14, 9), utworzCzas(2026, 12, 14, 12)};
}
}  // namespace

TEST(Rezerwacja, NowaJestAktywna)
{
    Rezerwacja r{1, "CAM-01", "Jan", przedzial()};
    EXPECT_EQ(r.id(), 1);
    EXPECT_EQ(r.zasobId(), "CAM-01");
    EXPECT_EQ(r.osoba(), "Jan");
    EXPECT_TRUE(r.aktywna());
}

TEST(Rezerwacja, WymagaZasobuIOsoby)
{
    EXPECT_THROW(Rezerwacja(1, "", "Jan", przedzial()), NiepoprawneDane);
    EXPECT_THROW(Rezerwacja(1, "CAM-01", "", przedzial()), NiepoprawneDane);
}

TEST(Rezerwacja, AnulowanieDezaktywuje)
{
    Rezerwacja r{1, "CAM-01", "Jan", przedzial()};
    r.anuluj();
    EXPECT_FALSE(r.aktywna());
}

TEST(Rezerwacja, PodwojneAnulowanieToBlad)
{
    Rezerwacja r{1, "CAM-01", "Jan", przedzial()};
    r.anuluj();
    EXPECT_THROW(r.anuluj(), NiepoprawneDane);
}

TEST(Rezerwacja, Opis)
{
    Rezerwacja r{3, "CAM-01", "Jan", przedzial()};
    EXPECT_EQ(r.opis(), "#3 [CAM-01] Jan (2026-12-14 09:00 - 2026-12-14 12:00)");
    r.anuluj();
    EXPECT_EQ(r.opis(), "#3 [CAM-01] Jan (2026-12-14 09:00 - 2026-12-14 12:00) ANULOWANA");
}
