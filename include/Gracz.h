#pragma once
#include "Plansza.h"
#include <optional>
#include <string>
#include <vector>

class Gracz {
protected:
    std::string nazwa;
    Plansza plansza;
    int oddaneStrzaly = 0;
    int celneStrzaly = 0;

public:
    explicit Gracz(std::string nazwaGracza) : nazwa(std::move(nazwaGracza)) {}
    virtual ~Gracz() = default;

    virtual void rozmiescStatki(const std::vector<SzablonStatku>& flota) = 0;
    virtual std::optional<Wspolrzedne> wybierzCel(
        const Plansza& planszaPrzeciwnika,
        std::optional<Wspolrzedne> klikniecieMyszy) = 0;
    virtual void powiadomOWyniku(Wspolrzedne cel, WynikStrzalu wynik) {}

    virtual void resetujStan() {
        plansza.wyczysc();
        oddaneStrzaly = 0;
        celneStrzaly = 0;
    }

    void zarejestrujWynikStrzalu(WynikStrzalu wynik) {
        if (wynik == WynikStrzalu::JuzStrzelano) return;
        ++oddaneStrzaly;
        if (wynik == WynikStrzalu::Trafiony || wynik == WynikStrzalu::Zatopiony) {
            ++celneStrzaly;
        }
    }

    int getOddaneStrzaly() const { return oddaneStrzaly; }
    int getCelneStrzaly() const { return celneStrzaly; }
    int getCelnoscProcent() const {
        if (oddaneStrzaly == 0) return 0;
        return (celneStrzaly * 100) / oddaneStrzaly;
    }

    Plansza& getPlansza() { return plansza; }
    const Plansza& getPlansza() const { return plansza; }
    const std::string& getNazwa() const { return nazwa; }
};

class GraczCzlowiek : public Gracz {
public:
    explicit GraczCzlowiek(std::string nazwaGracza) : Gracz(std::move(nazwaGracza)) {}

    void rozmiescStatki(const std::vector<SzablonStatku>& flota) override;
    std::optional<Wspolrzedne> wybierzCel(
        const Plansza& planszaPrzeciwnika,
        std::optional<Wspolrzedne> klikniecieMyszy) override;
};

class GraczKomputer : public Gracz {
private:
    std::vector<Wspolrzedne> celeDoDobicia;
    std::vector<Wspolrzedne> trafieniaAktualnegoStatku;

    bool czyByloTrafioneWTejSerii(Wspolrzedne pole) const;

public:
    explicit GraczKomputer(std::string nazwaGracza) : Gracz(std::move(nazwaGracza)) {}

    void rozmiescStatki(const std::vector<SzablonStatku>& flota) override;
    std::optional<Wspolrzedne> wybierzCel(
        const Plansza& planszaPrzeciwnika,
        std::optional<Wspolrzedne> klikniecieMyszy) override;
    void powiadomOWyniku(Wspolrzedne cel, WynikStrzalu wynik) override;
    void resetujStan() override;
};