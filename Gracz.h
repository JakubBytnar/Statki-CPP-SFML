#pragma once
#include "Plansza.h"
#include <optional>
#include <string>
#include <vector>

class Gracz {
protected:
    std::string nazwa;
    Plansza plansza;

public:
    explicit Gracz(std::string nazwaGracza) : nazwa(std::move(nazwaGracza)) {}
    virtual ~Gracz() = default;

    virtual void rozmiescStatki(const std::vector<SzablonStatku>& flota) = 0;
    virtual std::optional<Wspolrzedne> wybierzCel(
        const Plansza& planszaPrzeciwnika,
        std::optional<Wspolrzedne> klikniecieMyszy) = 0;
    virtual void powiadomOWyniku(Wspolrzedne cel, WynikStrzalu wynik) {}
    virtual void resetujStan() { plansza.wyczysc(); }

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

public:
    explicit GraczKomputer(std::string nazwaGracza) : Gracz(std::move(nazwaGracza)) {}

    void rozmiescStatki(const std::vector<SzablonStatku>& flota) override;
    std::optional<Wspolrzedne> wybierzCel(
        const Plansza& planszaPrzeciwnika,
        std::optional<Wspolrzedne> klikniecieMyszy) override;
    void powiadomOWyniku(Wspolrzedne cel, WynikStrzalu wynik) override;
    void resetujStan() override;
};