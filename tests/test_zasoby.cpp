#include <gtest/gtest.h>

#include <memory>
#include <vector>

#include "rezerwator/sprzet.hpp"
#include "rezerwator/wyjatki.hpp"

using namespace rezerwator;

TEST(Kamera, OpisZawieraParametry)
{
    Kamera k{"CAM-01", "Sony FX3", "E", "4K"};
    EXPECT_EQ(k.kategoria(), "Kamera");
    EXPECT_EQ(k.opis(), "[CAM-01] Kamera: Sony FX3 (mocowanie E, 4K)");
}

TEST(Kamera, Gettery)
{
    Kamera k{"CAM-01", "Sony FX3", "E", "4K"};
    EXPECT_EQ(k.id(), "CAM-01");
    EXPECT_EQ(k.nazwa(), "Sony FX3");
    EXPECT_EQ(k.mocowanie(), "E");
    EXPECT_EQ(k.rozdzielczosc(), "4K");
}

TEST(Kamera, WymagaDanych)
{
    EXPECT_THROW(Kamera("", "Sony", "E", "4K"), NiepoprawneDane);
    EXPECT_THROW(Kamera("CAM", "", "E", "4K"), NiepoprawneDane);
    EXPECT_THROW(Kamera("CAM", "Sony", "", "4K"), NiepoprawneDane);
    EXPECT_THROW(Kamera("CAM", "Sony", "E", ""), NiepoprawneDane);
}

TEST(Obiektyw, OpisZakresu)
{
    Obiektyw o{"OBJ-01", "Sigma", "E", 24, 70};
    EXPECT_EQ(o.kategoria(), "Obiektyw");
    EXPECT_EQ(o.opis(), "[OBJ-01] Obiektyw: Sigma (mocowanie E, 24-70 mm)");
}

TEST(Obiektyw, StalaOgniskowaBezMyslnika)
{
    Obiektyw o{"OBJ-02", "Samyang", "E", 35, 35};
    EXPECT_EQ(o.opis(), "[OBJ-02] Obiektyw: Samyang (mocowanie E, 35 mm)");
}

TEST(Obiektyw, NiepoprawnyZakresOgniskowych)
{
    EXPECT_THROW(Obiektyw("O", "x", "E", 0, 50), NiepoprawneDane);
    EXPECT_THROW(Obiektyw("O", "x", "E", -5, 50), NiepoprawneDane);
    EXPECT_THROW(Obiektyw("O", "x", "E", 70, 24), NiepoprawneDane);
    EXPECT_THROW(Obiektyw("O", "x", "", 24, 70), NiepoprawneDane);
}

TEST(Oswietlenie, OpisIMoc)
{
    Oswietlenie l{"LGT-01", "Aputure 300d", 300};
    EXPECT_EQ(l.mocW(), 300);
    EXPECT_EQ(l.kategoria(), "Oswietlenie");
    EXPECT_EQ(l.opis(), "[LGT-01] Oswietlenie: Aputure 300d (300 W)");
}

TEST(Oswietlenie, MocMusiBycDodatnia)
{
    EXPECT_THROW(Oswietlenie("L", "x", 0), NiepoprawneDane);
    EXPECT_THROW(Oswietlenie("L", "x", -10), NiepoprawneDane);
}

TEST(Mikrofon, OpisITyp)
{
    Mikrofon m{"MIC-01", "Rode NTG3", "shotgun"};
    EXPECT_EQ(m.typ(), "shotgun");
    EXPECT_EQ(m.kategoria(), "Mikrofon");
    EXPECT_EQ(m.opis(), "[MIC-01] Mikrofon: Rode NTG3 (shotgun)");
}

TEST(Mikrofon, WymagaTypu)
{
    EXPECT_THROW(Mikrofon("M", "x", ""), NiepoprawneDane);
}

TEST(Zasob, PolimorfizmPrzezWskaznikNaBaze)
{
    std::vector<std::unique_ptr<Zasob>> sprzet;
    sprzet.push_back(std::make_unique<Kamera>("C", "k", "E", "4K"));
    sprzet.push_back(std::make_unique<Mikrofon>("M", "m", "lavalier"));
    sprzet.push_back(std::make_unique<Oswietlenie>("L", "l", 100));

    std::vector<std::string> kategorie;
    for (const auto& z : sprzet) {
        kategorie.push_back(z->kategoria());
    }
    EXPECT_EQ(kategorie, (std::vector<std::string>{"Kamera", "Mikrofon", "Oswietlenie"}));
}
