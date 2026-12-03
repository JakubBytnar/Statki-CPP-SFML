# Gra w Statki (C++17 / SFML)

Okienkowa implementacja gry w statki napisana w języku C++ z wykorzystaniem biblioteki graficznej **SFML 2.6** oraz paradygmatów programowania obiektowego.

## Główne funkcjonalności
- **Kreator floty przed rozgrywką:** możliwość wyboru dowolnej liczby statków klasycznych (1–4 masztowych) oraz niestandardowych (ukośne 3- i 4-masztowe, kwadrat 2×2, spirala 3×3) lub skorzystania z gotowych zestawów.
- **Rozstawianie floty:** ręczne układanie statków myszką z podglądem kolizji, obracanie o 90° (`PPM` lub klawisz `R`) oraz automatyczne losowanie.
- **Pełne zasady gry:** walidacja odstępów między statkami (również po skosie), dodatkowe strzały po trafieniu oraz automatyczne oznaczanie wody wokół zatopionej jednostki.
- **Inteligentny przeciwnik (AI):** dwustanowy algorytm (*Polowanie* oraz *Dobijanie* uwzględniające również kierunki ukośne).

## Architektura obiektowa (OOP)
- **Abstrakcja:** klasa bazowa `Gracz` definiująca interfejs uczestnika rozgrywki poprzez metody czysto wirtualne.
- **Polimorfizm:** klasy pochodne `GraczCzlowiek` oraz `GraczKomputer` implementujące własne strategie wyboru celu i rozstawiania floty.
- **Hermetyzacja:** oddzielenie logiki planszy (`Plansza`), stanu jednostek (`Statek`) i szablonów kształtów (`SzablonStatku`) od warstwy renderowania (`Gra`, `Czcionka`).

## Wymagania i kompilacja
- Kompilator wspierający **C++17** (MinGW / MSVC / GCC)
- **CMake 3.16+** (biblioteka SFML 2.6.2 pobierana i linkowana jest automatycznie przez `FetchContent`)

```bash
cmake -B build
cmake --build build