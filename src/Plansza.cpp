#include "../include/Plansza.h"
#include <algorithm>
#include <random>

Plansza::Plansza()
    : siatka(ROZMIAR, std::vector<StanPola>(ROZMIAR, StanPola::Puste)) {}

void Plansza::wyczysc() {
    for (auto& wiersz : siatka) {
        std::fill(wiersz.begin(), wiersz.end(), StanPola::Puste);
    }
    statki.clear();
}

bool Plansza::czyWGranicach(int x, int y) const {
    return x >= 0 && x < ROZMIAR && y >= 0 && y < ROZMIAR;
}

bool Plansza::czyMoznaPostawic(Wspolrzedne start, const SzablonStatku& szablon, Obrot obrot) const {
    auto segmenty = szablon.pobierzObroconeSegmenty(obrot);

    for (const auto& seg : segmenty) {
        int nx = start.x + seg.x;
        int ny = start.y + seg.y;

        if (!czyWGranicach(nx, ny)) return false;

        // Sprawdzenie bufora 1 pola wokół każdego segmentu, aby inne statki się nie stykały
        for (int dy = -1; dy <= 1; ++dy) {
            for (int dx = -1; dx <= 1; ++dx) {
                int sx = nx + dx;
                int sy = ny + dy;
                if (czyWGranicach(sx, sy) && siatka[sy][sx] != StanPola::Puste) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool Plansza::dodajStatek(Wspolrzedne start, const SzablonStatku& szablon, Obrot obrot) {
    if (!czyMoznaPostawic(start, szablon, obrot)) {
        return false;
    }

    auto relatywne = szablon.pobierzObroconeSegmenty(obrot);
    std::vector<Wspolrzedne> pola;
    pola.reserve(relatywne.size());

    for (const auto& seg : relatywne) {
        int nx = start.x + seg.x;
        int ny = start.y + seg.y;
        siatka[ny][nx] = StanPola::Statek;
        pola.push_back({nx, ny});
    }

    statki.emplace_back(szablon.getNazwa(), pola);
    return true;
}

void Plansza::rozmiescLosowo(const std::vector<SzablonStatku>& flota) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> distPoz(0, ROZMIAR - 1);
    std::uniform_int_distribution<int> distObrot(0, 3);

    // Sortujemy malejąco po rozmiarze, aby duże kształty (np. spirala) zawsze znalazły miejsce
    std::vector<SzablonStatku> posortowanaFlota = flota;
    std::sort(posortowanaFlota.begin(), posortowanaFlota.end(),
              [](const SzablonStatku& a, const SzablonStatku& b) {
                  return a.getRozmiar() > b.getRozmiar();
              });

    const Obrot obroty[4] = {Obrot::Kat0, Obrot::Kat90, Obrot::Kat180, Obrot::Kat270};

    bool sukces = false;
    while (!sukces) {
        wyczysc();
        sukces = true;
        for (const auto& szablon : posortowanaFlota) {
            bool postawiony = false;
            for (int proba = 0; proba < 400; ++proba) {
                Wspolrzedne start{distPoz(gen), distPoz(gen)};
                Obrot obr = obroty[distObrot(gen)];
                if (dodajStatek(start, szablon, obr)) {
                    postawiony = true;
                    break;
                }
            }
            if (!postawiony) {
                sukces = false;
                break;
            }
        }
    }
}

void Plansza::oznaczWodeWokolStatku(const Statek& statek) {
    for (const auto& seg : statek.getSegmenty()) {
        siatka[seg.y][seg.x] = StanPola::Zatopiony;
        for (int dy = -1; dy <= 1; ++dy) {
            for (int dx = -1; dx <= 1; ++dx) {
                int nx = seg.x + dx;
                int ny = seg.y + dy;
                if (czyWGranicach(nx, ny) && siatka[ny][nx] == StanPola::Puste) {
                    siatka[ny][nx] = StanPola::Pudlo;
                }
            }
        }
    }
}

WynikStrzalu Plansza::przyjmijStrzal(Wspolrzedne cel) {
    if (!czyWGranicach(cel.x, cel.y)) return WynikStrzalu::JuzStrzelano;

    StanPola& pole = siatka[cel.y][cel.x];
    if (pole == StanPola::Pudlo || pole == StanPola::Trafiony || pole == StanPola::Zatopiony) {
        return WynikStrzalu::JuzStrzelano;
    }

    if (pole == StanPola::Puste) {
        pole = StanPola::Pudlo;
        return WynikStrzalu::Pudlo;
    }

    pole = StanPola::Trafiony;
    for (auto& statek : statki) {
        if (statek.czyZajmujePole(cel)) {
            statek.zarejestrujTrafienie();
            if (statek.czyZatopiony()) {
                oznaczWodeWokolStatku(statek);
                return WynikStrzalu::Zatopiony;
            }
            return WynikStrzalu::Trafiony;
        }
    }
    return WynikStrzalu::Trafiony;
}

bool Plansza::czyBylStrzal(Wspolrzedne cel) const {
    if (!czyWGranicach(cel.x, cel.y)) return true;
    StanPola pole = siatka[cel.y][cel.x];
    return pole == StanPola::Pudlo || pole == StanPola::Trafiony || pole == StanPola::Zatopiony;
}

bool Plansza::czyWszystkieZatopione() const {
    if (statki.empty()) return false;
    for (const auto& statek : statki) {
        if (!statek.czyZatopiony()) return false;
    }
    return true;
}

int Plansza::getLiczbaPozostalychStatkow() const {
    int aktywne = 0;
    for (const auto& statek : statki) {
        if (!statek.czyZatopiony()) ++aktywne;
    }
    return aktywne;
}

int Plansza::getLiczbaWszystkichStatkow() const {
    return static_cast<int>(statki.size());
}

StanPola Plansza::getStanPola(int x, int y) const {
    return siatka[y][x];
}