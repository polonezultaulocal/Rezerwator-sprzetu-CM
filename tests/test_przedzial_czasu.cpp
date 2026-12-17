#include <gtest/gtest.h>

#include "rezerwator/przedzial_czasu.hpp"
#include "rezerwator/wyjatki.hpp"

using namespace rezerwator;

namespace {
PrzedzialCzasu p(int g1, int g2)
{
    return PrzedzialCzasu{utworzCzas(2026, 12, 14, g1), utworzCzas(2026, 12, 14, g2)};
}
}  // namespace

TEST(PrzedzialCzasu, PrzechowujePoczatekIKoniec)
{
    const auto przedzial = p(9, 12);
    EXPECT_EQ(przedzial.poczatek(), utworzCzas(2026, 12, 14, 9));
    EXPECT_EQ(przedzial.koniec(), utworzCzas(2026, 12, 14, 12));
}

TEST(PrzedzialCzasu, KoniecMusiBycPoPoczatku)
{
    EXPECT_THROW(p(12, 9), NiepoprawnyPrzedzial);
}

TEST(PrzedzialCzasu, PrzedzialZerowejDlugosciJestNiepoprawny)
{
    EXPECT_THROW(p(10, 10), NiepoprawnyPrzedzial);
}

TEST(PrzedzialCzasu, NiepoprawnyPrzedzialJestTezNiepoprawnymiDanymi)
{
    EXPECT_THROW(p(12, 9), NiepoprawneDane);
    EXPECT_THROW(p(12, 9), BladRezerwacji);
}

TEST(PrzedzialCzasu, CzesciowoNachodzace)
{
    EXPECT_TRUE(p(9, 12).nachodziNa(p(11, 14)));
    EXPECT_TRUE(p(11, 14).nachodziNa(p(9, 12)));
}

TEST(PrzedzialCzasu, JedenWewnatrzDrugiego)
{
    EXPECT_TRUE(p(9, 18).nachodziNa(p(11, 12)));
    EXPECT_TRUE(p(11, 12).nachodziNa(p(9, 18)));
}

TEST(PrzedzialCzasu, TakieSameKolidują)
{
    EXPECT_TRUE(p(9, 12).nachodziNa(p(9, 12)));
}

TEST(PrzedzialCzasu, StykajaceSieNieKolidują)
{
    EXPECT_FALSE(p(9, 12).nachodziNa(p(12, 14)));
    EXPECT_FALSE(p(12, 14).nachodziNa(p(9, 12)));
}

TEST(PrzedzialCzasu, RozlacznNieKolidują)
{
    EXPECT_FALSE(p(8, 9).nachodziNa(p(10, 11)));
}

TEST(PrzedzialCzasu, Opis)
{
    EXPECT_EQ(p(9, 12).opis(), "2026-12-14 09:00 - 2026-12-14 12:00");
}
