#include "Gracz.h"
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

void GraczKomputer::rozmiescStatki(const std::vector<SzablonStatku>& flota) {
    celeDoDobicia.clear();
    plansza.rozmiescLosowo(flota);
}

void GraczKomputer::resetujStan() {
    Gracz::resetujStan();
    celeDoDobicia.clear();
}

std::optional<Wspolrzedne> GraczKomputer::wybierzCel(
    const Plansza& planszaPrzeciwnika,
    std::optional<Wspolrzedne>) {
    // Tryb 1: Dobijanie trafionego statku (w tym ukośnego)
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
    if (wynik == WynikStrzalu::Trafiony) {
        // Najpierw dodajemy przekątne, a na wierzch stosu sąsiadów pion/poziom
        celeDoDobicia.push_back({cel.x + 1, cel.y + 1});
        celeDoDobicia.push_back({cel.x - 1, cel.y - 1});
        celeDoDobicia.push_back({cel.x + 1, cel.y - 1});
        celeDoDobicia.push_back({cel.x - 1, cel.y + 1});

        celeDoDobicia.push_back({cel.x + 1, cel.y});
        celeDoDobicia.push_back({cel.x - 1, cel.y});
        celeDoDobicia.push_back({cel.x, cel.y + 1});
        celeDoDobicia.push_back({cel.x, cel.y - 1});
    } else if (wynik == WynikStrzalu::Zatopiony) {
        celeDoDobicia.clear();
    }
}