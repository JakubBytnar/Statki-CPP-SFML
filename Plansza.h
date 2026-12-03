#pragma once
#include "Statek.h"
#include "Typy.h"
#include <vector>

class Plansza {
public:
    static constexpr int ROZMIAR = 10;

private:
    std::vector<std::vector<StanPola>> siatka;
    std::vector<Statek> statki;

    void oznaczWodeWokolStatku(const Statek& statek);

public:
    Plansza();

    void wyczysc();
    bool czyWGranicach(int x, int y) const;
    bool czyMoznaPostawic(Wspolrzedne start, const SzablonStatku& szablon, Obrot obrot) const;
    bool dodajStatek(Wspolrzedne start, const SzablonStatku& szablon, Obrot obrot);
    void rozmiescLosowo(const std::vector<SzablonStatku>& flota);

    WynikStrzalu przyjmijStrzal(Wspolrzedne cel);
    bool czyBylStrzal(Wspolrzedne cel) const;
    bool czyWszystkieZatopione() const;
    int getLiczbaPozostalychStatkow() const;
    int getLiczbaWszystkichStatkow() const;
    StanPola getStanPola(int x, int y) const;
};