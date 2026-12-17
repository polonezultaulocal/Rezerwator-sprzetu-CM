#include <gtest/gtest.h>

#include <memory>

#include "rezerwator/menedzer_rezerwacji.hpp"
#include "rezerwator/sprzet.hpp"
#include "rezerwator/wyjatki.hpp"

using namespace rezerwator;

namespace {

PrzedzialCzasu p(int g1, int g2, unsigned dzien = 14)
{
    return PrzedzialCzasu{utworzCzas(2026, 12, dzien, g1), utworzCzas(2026, 12, dzien, g2)};
}

class MenedzerTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        m.dodajZasob(std::make_unique<Kamera>("CAM-01", "Sony FX3", "E", "4K"));
        m.dodajZasob(std::make_unique<Mikrofon>("MIC-01", "Rode", "shotgun"));
    }
    MenedzerRezerwacji m;
};

}  // namespace

// ---------- katalog ----------

TEST_F(MenedzerTest, ZasobyWKolejnosciDodania)
{
    const auto lista = m.zasoby();
    ASSERT_EQ(lista.size(), 2u);
    EXPECT_EQ(lista[0]->id(), "CAM-01");
    EXPECT_EQ(lista[1]->id(), "MIC-01");
}

TEST_F(MenedzerTest, ZnajdowanieZasobuPoId)
{
    EXPECT_EQ(m.zasob("MIC-01").kategoria(), "Mikrofon");
}

TEST_F(MenedzerTest, NieznanyZasob)
{
    EXPECT_THROW(m.zasob("XXX"), NieznanyZasob);
}

TEST_F(MenedzerTest, DuplikatIdOdrzucony)
{
    EXPECT_THROW(m.dodajZasob(std::make_unique<Mikrofon>("CAM-01", "inny", "lavalier")),
                 NiepoprawneDane);
    EXPECT_EQ(m.zasoby().size(), 2u);
}

TEST_F(MenedzerTest, NullptrOdrzucony)
{
    EXPECT_THROW(m.dodajZasob(nullptr), NiepoprawneDane);
}

// ---------- rezerwowanie ----------

TEST_F(MenedzerTest, PierwszaRezerwacjaMaNumer1)
{
    EXPECT_EQ(m.zarezerwuj("CAM-01", "Jan", p(9, 12)), 1);
    EXPECT_EQ(m.zarezerwuj("CAM-01", "Anna", p(12, 14)), 2);
}

TEST_F(MenedzerTest, NieznanyZasobPrzyRezerwacji)
{
    EXPECT_THROW(m.zarezerwuj("XXX", "Jan", p(9, 12)), NieznanyZasob);
}

TEST_F(MenedzerTest, PustaOsobaOdrzucona)
{
    EXPECT_THROW(m.zarezerwuj("CAM-01", "", p(9, 12)), NiepoprawneDane);
}

TEST_F(MenedzerTest, OdrzuconaRezerwacjaNieZuzywaNumeru)
{
    EXPECT_THROW(m.zarezerwuj("CAM-01", "", p(9, 12)), NiepoprawneDane);
    m.zarezerwuj("CAM-01", "Jan", p(9, 12));
    EXPECT_THROW(m.zarezerwuj("CAM-01", "Anna", p(10, 11)), KonfliktTerminow);
    EXPECT_EQ(m.zarezerwuj("CAM-01", "Anna", p(12, 13)), 2);
}

TEST_F(MenedzerTest, KonfliktTerminowZNumeremKolidujacej)
{
    const int id = m.zarezerwuj("CAM-01", "Jan", p(9, 12));
    try {
        m.zarezerwuj("CAM-01", "Anna", p(11, 13));
        FAIL() << "oczekiwano KonfliktTerminow";
    } catch (const KonfliktTerminow& e) {
        EXPECT_EQ(e.idKolidujacej(), id);
    }
}

TEST_F(MenedzerTest, StykajaceSieRezerwacjeSaDozwolone)
{
    m.zarezerwuj("CAM-01", "Jan", p(9, 12));
    EXPECT_NO_THROW(m.zarezerwuj("CAM-01", "Anna", p(12, 14)));
    EXPECT_NO_THROW(m.zarezerwuj("CAM-01", "Piotr", p(7, 9)));
}

TEST_F(MenedzerTest, TenSamCzasNaInnymZasobieJestOk)
{
    m.zarezerwuj("CAM-01", "Jan", p(9, 12));
    EXPECT_NO_THROW(m.zarezerwuj("MIC-01", "Jan", p(9, 12)));
}

TEST_F(MenedzerTest, InnyDzienJestOk)
{
    m.zarezerwuj("CAM-01", "Jan", p(9, 12, 14));
    EXPECT_NO_THROW(m.zarezerwuj("CAM-01", "Anna", p(9, 12, 15)));
}

// ---------- anulowanie ----------

TEST_F(MenedzerTest, AnulowanieZwalniaTermin)
{
    const int id = m.zarezerwuj("CAM-01", "Jan", p(9, 12));
    m.anuluj(id);
    EXPECT_NO_THROW(m.zarezerwuj("CAM-01", "Anna", p(9, 12)));
}

TEST_F(MenedzerTest, AnulowanieNieznanejRezerwacji)
{
    EXPECT_THROW(m.anuluj(42), NieznanaRezerwacja);
}

TEST_F(MenedzerTest, PodwojneAnulowanie)
{
    const int id = m.zarezerwuj("CAM-01", "Jan", p(9, 12));
    m.anuluj(id);
    EXPECT_THROW(m.anuluj(id), NiepoprawneDane);
}

// ---------- dostępność i harmonogram ----------

TEST_F(MenedzerTest, CzyDostepny)
{
    EXPECT_TRUE(m.czyDostepny("CAM-01", p(9, 12)));
    m.zarezerwuj("CAM-01", "Jan", p(9, 12));
    EXPECT_FALSE(m.czyDostepny("CAM-01", p(11, 13)));
    EXPECT_TRUE(m.czyDostepny("CAM-01", p(12, 13)));
    EXPECT_TRUE(m.czyDostepny("MIC-01", p(9, 12)));
}

TEST_F(MenedzerTest, CzyDostepnyNieznanyZasob)
{
    EXPECT_THROW(m.czyDostepny("XXX", p(9, 12)), NieznanyZasob);
}

TEST_F(MenedzerTest, HarmonogramPosortowanyIBezAnulowanych)
{
    m.zarezerwuj("CAM-01", "Anna", p(14, 16));
    const int doAnulowania = m.zarezerwuj("CAM-01", "Piotr", p(12, 13));
    m.zarezerwuj("CAM-01", "Jan", p(9, 11));
    m.zarezerwuj("MIC-01", "Ola", p(9, 11));
    m.anuluj(doAnulowania);

    const auto lista = m.rezerwacjeZasobu("CAM-01");
    ASSERT_EQ(lista.size(), 2u);
    EXPECT_EQ(lista[0]->osoba(), "Jan");
    EXPECT_EQ(lista[1]->osoba(), "Anna");
}

TEST_F(MenedzerTest, HarmonogramPustyIBlad)
{
    EXPECT_TRUE(m.rezerwacjeZasobu("CAM-01").empty());
    EXPECT_THROW(m.rezerwacjeZasobu("XXX"), NieznanyZasob);
}

TEST_F(MenedzerTest, WszystkieWyjatkiDziedzicząPoBladRezerwacji)
{
    EXPECT_THROW(m.zasob("XXX"), BladRezerwacji);
    EXPECT_THROW(m.anuluj(42), BladRezerwacji);
    m.zarezerwuj("CAM-01", "Jan", p(9, 12));
    EXPECT_THROW(m.zarezerwuj("CAM-01", "Anna", p(9, 12)), BladRezerwacji);
}
