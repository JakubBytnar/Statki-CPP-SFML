#pragma once
#include <algorithm>
#include <string>
#include <vector>

struct Wspolrzedne {
    int x = 0; // 0..9 (A..J)
    int y = 0; // 0..9 (1..10)

    bool operator==(const Wspolrzedne& inne) const {
        return x == inne.x && y == inne.y;
    }
};

enum class Obrot {
    Kat0,
    Kat90,
    Kat180,
    Kat270
};

inline Obrot nastepnyObrot(Obrot aktualny) {
    switch (aktualny) {
        case Obrot::Kat0:   return Obrot::Kat90;
        case Obrot::Kat90:  return Obrot::Kat180;
        case Obrot::Kat180: return Obrot::Kat270;
        case Obrot::Kat270: return Obrot::Kat0;
    }
    return Obrot::Kat0;
}

class SzablonStatku {
private:
    std::string nazwa;
    std::vector<Wspolrzedne> bazoweSegmenty;

public:
    SzablonStatku(std::string nazwaStatku, std::vector<Wspolrzedne> segmenty)
        : nazwa(std::move(nazwaStatku)), bazoweSegmenty(std::move(segmenty)) {}

    const std::string& getNazwa() const { return nazwa; }
    int getRozmiar() const { return static_cast<int>(bazoweSegmenty.size()); }
    const std::vector<Wspolrzedne>& getBazoweSegmenty() const { return bazoweSegmenty; }

    // Obraca kształt o wielokrotność 90 stopni i normalizuje do lewego górnego rogu (0,0)
    std::vector<Wspolrzedne> pobierzObroconeSegmenty(Obrot obrot) const {
        std::vector<Wspolrzedne> wynik;
        wynik.reserve(bazoweSegmenty.size());

        int minX = 1000;
        int minY = 1000;

        for (const auto& p : bazoweSegmenty) {
            Wspolrzedne ob{p.x, p.y};
            if (obrot == Obrot::Kat90) {
                ob = {-p.y, p.x};
            } else if (obrot == Obrot::Kat180) {
                ob = {-p.x, -p.y};
            } else if (obrot == Obrot::Kat270) {
                ob = {p.y, -p.x};
            }
            minX = std::min(minX, ob.x);
            minY = std::min(minY, ob.y);
            wynik.push_back(ob);
        }

        for (auto& p : wynik) {
            p.x -= minX;
            p.y -= minY;
        }
        return wynik;
    }
};

enum class StanPola {
    Puste,
    Statek,
    Pudlo,
    Trafiony,
    Zatopiony
};

enum class WynikStrzalu {
    Pudlo,
    Trafiony,
    Zatopiony,
    JuzStrzelano
};