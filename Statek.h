#pragma once
#include "Typy.h"
#include <string>
#include <vector>

class Statek {
private:
    std::string nazwa;
    std::vector<Wspolrzedne> segmenty;
    int trafienia = 0;

public:
    Statek(std::string nazwaStatku, const std::vector<Wspolrzedne>& pola)
        : nazwa(std::move(nazwaStatku)), segmenty(pola), trafienia(0) {}

    bool czyZajmujePole(Wspolrzedne cel) const {
        for (const auto& seg : segmenty) {
            if (seg == cel) return true;
        }
        return false;
    }

    void zarejestrujTrafienie() {
        if (trafienia < static_cast<int>(segmenty.size())) {
            ++trafienia;
        }
    }

    bool czyZatopiony() const {
        return trafienia >= static_cast<int>(segmenty.size());
    }

    const std::vector<Wspolrzedne>& getSegmenty() const {
        return segmenty;
    }

    const std::string& getNazwa() const {
        return nazwa;
    }
};