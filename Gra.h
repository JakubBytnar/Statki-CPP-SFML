#pragma once
#include "Czcionka.h"
#include "Gracz.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <optional>
#include <string>
#include <vector>

enum class StanGry {
    KonfiguracjaFloty,
    Rozstawianie,
    TuraGracza,
    TuraKomputera,
    KoniecGry
};

struct PozycjaKataloguStatkow {
    SzablonStatku szablon;
    int ilosc = 0;
};

class Gra {
private:
    static constexpr unsigned int SZEROKOSC_OKNA = 1040;
    static constexpr unsigned int WYSOKOSC_OKNA = 660;
    static constexpr float ROZMIAR_KOMORKI = 38.0f;
    static constexpr float LEWA_PLANSZA_X = 75.0f;
    static constexpr float PRAWA_PLANSZA_X = 575.0f;
    static constexpr float PLANSZA_Y = 160.0f;

    static constexpr int MAKS_STATKOW = 15;
    static constexpr int MAKS_POL_FLOTY = 30;

    sf::RenderWindow okno;
    std::unique_ptr<Gracz> czlowiek;
    std::unique_ptr<Gracz> komputer;

    StanGry stan = StanGry::KonfiguracjaFloty;
    std::string komunikatStatusu;

    std::vector<PozycjaKataloguStatkow> katalogStatkow;
    std::vector<SzablonStatku> wybranaFlota;
    size_t indeksAktualnegoStatku = 0;
    Obrot aktualnyObrot = Obrot::Kat0;

    float licznikCzasuAI = 0.0f;

    void inicjalizujKatalog();
    void ustawZestawKlasyczny();
    void ustawZestawTaktyczny();
    void wyczyscKatalog();
    int obliczLacznaLiczbeStatkow() const;
    int obliczLacznaLiczbePol() const;

    void przejdzDoKonfiguracji();
    void rozpocznijBitweZKonfiguracji();
    void wyczyscRozstawienieGracza();

    void obsluzZdarzenia();
    void obsluzKlikniecieKonfiguracji(sf::Vector2f klikPozycja);
    void aktualizuj(float dt);
    void rysuj();
    void rysujEkranKonfiguracji();
    void rysujStatystykiKoncowe();

    std::optional<Wspolrzedne> pobierzPolePodMysza(float poczatekX, float poczatekY) const;
    void rysujPlansze(const Plansza& plansza, float poczatekX, float poczatekY, bool ukryjStatki, const std::string& tytul);
    void rysujPodgladStatku();
    void rysujKrzyzyk(float px, float py, float rozmiar, sf::Color kolor);
    void rysujPrzycisk(sf::FloatRect obszar, const std::string& tekst, sf::Color kolorBazowy);

public:
    Gra();
    void uruchom();
};