#include "../include/Gracz.h"
#include <cmath>
#include <random>

void GraczCzlowiek::rozmiescStatki(const std::vector<SzablonStatku>& flota) {
    plansza.rozmiescLosowo(flota);
}

std::optional<Wspolrzedne> GraczCzlowiek::wybierzCel(
    const Plansza& planszaPrzeciwnika,
    std::optional<Wspolrzedne> klikniecieMyszy) {
    if (!klikniecieMyszy.has_value()) {
        return std::nullopt;
    }
    if (!planszaPrzeciwnika.czyBylStrzal(*klikniecieMyszy)) {
        return klikniecieMyszy;
    }
    return std::nullopt;
}

bool GraczKomputer::czyByloTrafioneWTejSerii(Wspolrzedne pole) const {
    for (const auto& t : trafieniaAktualnegoStatku) {
        if (t == pole) return true;
    }
    return false;
}

void GraczKomputer::rozmiescStatki(const std::vector<SzablonStatku>& flota) {
    celeDoDobicia.clear();
    trafieniaAktualnegoStatku.clear();
    plansza.rozmiescLosowo(flota);
}

void GraczKomputer::resetujStan() {
    Gracz::resetujStan();
    celeDoDobicia.clear();
    trafieniaAktualnegoStatku.clear();
}

std::optional<Wspolrzedne> GraczKomputer::wybierzCel(
    const Plansza& planszaPrzeciwnika,
    std::optional<Wspolrzedne>) {
    // Tryb 1: Dobijanie trafionego statku (z priorytetem na wykryty kierunek)
    while (!celeDoDobicia.empty()) {
        Wspolrzedne kandydat = celeDoDobicia.back();
        celeDoDobicia.pop_back();
        if (planszaPrzeciwnika.czyWGranicach(kandydat.x, kandydat.y) &&
            !planszaPrzeciwnika.czyBylStrzal(kandydat)) {
            return kandydat;
        }
    }

    // Tryb 2: Polowanie losowe
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, Plansza::ROZMIAR - 1);

    while (true) {
        Wspolrzedne cel{dist(gen), dist(gen)};
        if (!planszaPrzeciwnika.czyBylStrzal(cel)) {
            return cel;
        }
    }
}

void GraczKomputer::powiadomOWyniku(Wspolrzedne cel, WynikStrzalu wynik) {
    if (wynik == WynikStrzalu::Zatopiony) {
        celeDoDobicia.clear();
        trafieniaAktualnegoStatku.clear();
        return;
    }

    if (wynik == WynikStrzalu::Trafiony) {
        trafieniaAktualnegoStatku.push_back(cel);

        // Bazowe otoczenie 8 pól (najpierw skosy, na wierzch boki) jako zabezpieczenie dla kształtów 2x2 i spirali
        celeDoDobicia.push_back({cel.x + 1, cel.y + 1});
        celeDoDobicia.push_back({cel.x - 1, cel.y - 1});
        celeDoDobicia.push_back({cel.x + 1, cel.y - 1});
        celeDoDobicia.push_back({cel.x - 1, cel.y + 1});

        celeDoDobicia.push_back({cel.x + 1, cel.y});
        celeDoDobicia.push_back({cel.x - 1, cel.y});
        celeDoDobicia.push_back({cel.x, cel.y + 1});
        celeDoDobicia.push_back({cel.x, cel.y - 1});

        // Jeśli mamy co najmniej 2 trafienia w ten statek, wyznaczamy wektor (dx, dy)
        // i wrzucamy na sam szczyt stosu oba końce tej linii (działa dla pionu, poziomu i ukosów!)
        if (trafieniaAktualnegoStatku.size() >= 2) {
            Wspolrzedne poprzednie = trafieniaAktualnegoStatku.front();
            for (int i = static_cast<int>(trafieniaAktualnegoStatku.size()) - 2; i >= 0; --i) {
                const auto& kandydat = trafieniaAktualnegoStatku[i];
                if (std::abs(cel.x - kandydat.x) <= 1 && std::abs(cel.y - kandydat.y) <= 1) {
                    poprzednie = kandydat;
                    break;
                }
            }

            int dx = cel.x - poprzednie.x;
            int dy = cel.y - poprzednie.y;
            int krokX = (dx > 0) ? 1 : (dx < 0 ? -1 : 0);
            int krokY = (dy > 0) ? 1 : (dy < 0 ? -1 : 0);

            if (krokX != 0 || krokY != 0) {
                // Szukamy przeciwnego końca dotychczas trafionej linii
                Wspolrzedne przeciwnyKoniec = cel;
                while (czyByloTrafioneWTejSerii({przeciwnyKoniec.x - krokX, przeciwnyKoniec.y - krokY})) {
                    przeciwnyKoniec.x -= krokX;
                    przeciwnyKoniec.y -= krokY;
                }
                przeciwnyKoniec.x -= krokX;
                przeciwnyKoniec.y -= krokY;

                // Kontynuacja w przód będzie pobrana jako PIERWSZA, a przeciwny koniec jako DRUGI
                celeDoDobicia.push_back(przeciwnyKoniec);
                celeDoDobicia.push_back({cel.x + krokX, cel.y + krokY});
            }
        }
    }
}