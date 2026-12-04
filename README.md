# Statki (C++ / SFML)

Gra w Statki napisana w języku **C++17** z wykorzystaniem biblioteki graficznej **SFML 2.6.2**, oferująca rozgrywkę przeciwko komputerowi (AI) w trybie klasycznym oraz taktycznym.

## Funkcje gry
* **Dwa tryby rozgrywki:**
    * **Klasyczny** — standardowa flota statków od jedno- do czteromasztowca.
    * **Taktyczny** — niestandardowe formacje (`UKOSNY-3`, `UKOSNY-4`, `KWADRAT 2X2`, `SPIRALA 3X3`).
* **Faza przygotowania floty:** ręczne ustawianie okrętów z możliwością obrotu (`R`), automatyczne rozmieszczenie (`LOSUJ`) oraz czyszczenie planszy (`WYCZYSC`).
* **Walka z komputerem:** przejrzysty podział na planszę gracza i radar przeciwnika z oznaczaniem trafień (`[X]`) i pudeł (`[O]`).
* **Samodzielny plik wykonywalny:** konfiguracja CMake linkuje SFML oraz biblioteki standardowe statycznie, dzięki czemu skompilowany plik `.exe` działa bez zewnętrznych plików `.dll`.

## Struktura projektu

```text
Statki-CPP-SFML/
├── include/          # Pliki nagłówkowe (.h)
│   ├── Czcionka.h
│   ├── Gra.h
│   ├── Gracz.h
│   ├── Plansza.h
│   ├── Statek.h
│   └── Typy.h
├── src/              # Pliki źródłowe (.cpp)
│   ├── main.cpp
│   ├── Gra.cpp
│   ├── Gracz.cpp
│   └── Plansza.cpp
├── CMakeLists.txt    # Konfiguracja CMake (automatyczne pobieranie SFML 2.6.2)
├── .gitignore
└── README.md