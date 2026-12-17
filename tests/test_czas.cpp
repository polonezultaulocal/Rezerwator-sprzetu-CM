#include <gtest/gtest.h>

#include "rezerwator/czas.hpp"
#include "rezerwator/wyjatki.hpp"

using namespace rezerwator;

TEST(Czas, UtworzIFormatujDajaTenSamTekst)
{
    EXPECT_EQ(formatuj(utworzCzas(2026, 12, 14, 9, 5)), "2026-12-14 09:05");
}

TEST(Czas, DomyslnaGodzinaToPolnoc)
{
    EXPECT_EQ(formatuj(utworzCzas(2026, 1, 2)), "2026-01-02 00:00");
}

TEST(Czas, RokPrzestepny)
{
    EXPECT_NO_THROW(utworzCzas(2028, 2, 29));
    EXPECT_THROW(utworzCzas(2027, 2, 29), NiepoprawneDane);
}

TEST(Czas, NiepoprawnaDataLubGodzina)
{
    EXPECT_THROW(utworzCzas(2026, 13, 1), NiepoprawneDane);
    EXPECT_THROW(utworzCzas(2026, 4, 31), NiepoprawneDane);
    EXPECT_THROW(utworzCzas(2026, 4, 1, 24, 0), NiepoprawneDane);
    EXPECT_THROW(utworzCzas(2026, 4, 1, 12, 60), NiepoprawneDane);
    EXPECT_THROW(utworzCzas(2026, 4, 1, -1, 0), NiepoprawneDane);
}

TEST(Czas, ParsowanieTekstu)
{
    EXPECT_EQ(parsujCzas("2026-12-14", "09:30"), utworzCzas(2026, 12, 14, 9, 30));
}

TEST(Czas, ParsowanieOdrzucaZlyFormat)
{
    EXPECT_THROW(parsujCzas("14-12-2026", "09:30"), NiepoprawneDane);
    EXPECT_THROW(parsujCzas("2026/12/14", "09:30"), NiepoprawneDane);
    EXPECT_THROW(parsujCzas("2026-12-14", "0930"), NiepoprawneDane);
    EXPECT_THROW(parsujCzas("2026-12-14", "09:30x"), NiepoprawneDane);
    EXPECT_THROW(parsujCzas("2026-12-14 x", "09:30"), NiepoprawneDane);
    EXPECT_THROW(parsujCzas("", ""), NiepoprawneDane);
}

TEST(Czas, ParsowanieOdrzucaNieistniejacaDate)
{
    EXPECT_THROW(parsujCzas("2026-02-30", "10:00"), NiepoprawneDane);
}
