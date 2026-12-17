# Rezerwator – rezerwacja sprzętu redakcji filmowej / foto

Program konsolowy w C++20 do rezerwowania sprzętu i wyposażenia redakcji (kamery, obiektywy,
oświetlenie, mikrofony). Pilnuje, żeby ten sam sprzęt nie został zarezerwowany przez dwie osoby
w tym samym czasie.


## Funkcje (v0.1.0) - wip!!

- katalog sprzętu z kilkoma rodzajami (`Kamera`, `Obiektyw`, `Oswietlenie`, `Mikrofon`),
- rezerwowanie sprzętu na przedział czasu z wykrywaniem konfliktów (terminy stykające się końcem
  i początkiem nie kolidują),
- anulowanie rezerwacji, sprawdzanie dostępności, harmonogram sprzętu,
- własne wyjątki dla każdej klasy błędów.

### Plan kolejnych wersji

| Wersja | Zakres |
|---|---|
| v0.2.0 | rezerwacje cykliczne, zestawy sprzętu (kompozycja), zapis i odczyt z pliku |
| v1.0.0 | reguły rezerwacji (limit długości, sprzęt w serwisie), harmonogram osoby, komplet dokumentacji |


## Budowanie i uruchomienie

Wymagania: kompilator C++20 (g++ 11+), CMake 3.20+. GoogleTest jest używany z systemu
(`libgtest-dev`) albo pobierany automatycznie przez CMake.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/rezerwator --wersja
./build/rezerwator          # polecenia ze standardowego wejścia
```

### Polecenia

| Polecenie | Znaczenie |
|---|---|
| `ZASOBY` | wypisuje katalog sprzętu |
| `REZERWUJ id osoba RRRR-MM-DD GG:MM RRRR-MM-DD GG:MM` | rezerwuje sprzęt na przedział |
| `ANULUJ numer` | anuluje rezerwację |
| `HARMONOGRAM id` | aktywne rezerwacje sprzętu, posortowane po czasie |
| `END` lub pusty wiersz | koniec |

Przykład:

```
$ printf 'REZERWUJ CAM-01 Jan 2026-12-14 09:00 2026-12-14 12:00\nREZERWUJ CAM-01 Anna 2026-12-14 11:00 2026-12-14 13:00\n' | ./build/rezerwator
zarezerwowano nr 1
blad: termin koliduje z rezerwacja nr 1
```

## Testy

Jedno polecenie, po zbudowaniu projektu:

```bash
ctest --test-dir build --output-on-failure
```

Testy jednostkowe (GoogleTest) obejmują każdą klasę domenową, w tym przypadki brzegowe
(stykające się terminy, rok przestępny, przedział zerowej długości) i błędne dane.

## Diagram klas

```mermaid
classDiagram
    class Zasob {
        <<abstract>>
        -id : string
        -nazwa : string
        +kategoria() string*
        +opis() string
    }
    class Kamera
    class Obiektyw
    class Oswietlenie
    class Mikrofon
    Zasob <|-- Kamera
    Zasob <|-- Obiektyw
    Zasob <|-- Oswietlenie
    Zasob <|-- Mikrofon

    class PrzedzialCzasu {
        -poczatek : Czas
        -koniec : Czas
        +nachodziNa(inny) bool
    }
    class Rezerwacja {
        -id : int
        -zasobId : string
        -osoba : string
        -aktywna : bool
        +anuluj()
    }
    class MenedzerRezerwacji {
        +dodajZasob(zasob)
        +zarezerwuj(zasobId, osoba, przedzial) int
        +anuluj(id)
        +czyDostepny(zasobId, przedzial) bool
        +rezerwacjeZasobu(zasobId)
    }
    MenedzerRezerwacji "1" *-- "*" Zasob : posiada
    MenedzerRezerwacji "1" *-- "*" Rezerwacja
    Rezerwacja *-- PrzedzialCzasu

    class BladRezerwacji
    class NiepoprawneDane
    class NiepoprawnyPrzedzial
    class NieznanyZasob
    class NieznanaRezerwacja
    class KonfliktTerminow
    BladRezerwacji <|-- NiepoprawneDane
    NiepoprawneDane <|-- NiepoprawnyPrzedzial
    BladRezerwacji <|-- NieznanyZasob
    BladRezerwacji <|-- NieznanaRezerwacja
    BladRezerwacji <|-- KonfliktTerminow
```

## Mapa koncepcji obiektowych

do uzupelnienia

## Rejestr użycia LLM

do uzupelnienia
