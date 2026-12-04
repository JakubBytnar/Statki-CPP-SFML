#include "../include/Gra.h"
#include <algorithm>

Gra::Gra()
    : okno(sf::VideoMode(SZEROKOSC_OKNA, WYSOKOSC_OKNA),
           "Gra w Statki - Projekt C++ (SFML)",
           sf::Style::Titlebar | sf::Style::Close) {
    okno.setFramerateLimit(60);
    czlowiek = std::make_unique<GraczCzlowiek>("Gracz");
    komputer = std::make_unique<GraczKomputer>("Komputer");

    inicjalizujKatalog();
    ustawZestawTaktyczny();
    przejdzDoKonfiguracji();
}

void Gra::inicjalizujKatalog() {
    katalogStatkow.clear();

    katalogStatkow.push_back({
        SzablonStatku("JEDNOMASZTOWIEC", {{0, 0}}), 0
    });
    katalogStatkow.push_back({
        SzablonStatku("DWUMASZTOWIEC", {{0, 0}, {1, 0}}), 0
    });
    katalogStatkow.push_back({
        SzablonStatku("TROJMASZTOWIEC", {{0, 0}, {1, 0}, {2, 0}}), 0
    });
    katalogStatkow.push_back({
        SzablonStatku("CZTEROMASZTOWIEC", {{0, 0}, {1, 0}, {2, 0}, {3, 0}}), 0
    });
    katalogStatkow.push_back({
        SzablonStatku("UKOSNY-3", {{0, 0}, {1, 1}, {2, 2}}), 0
    });
    katalogStatkow.push_back({
        SzablonStatku("UKOSNY-4", {{0, 0}, {1, 1}, {2, 2}, {3, 3}}), 0
    });
    katalogStatkow.push_back({
        SzablonStatku("KWADRAT 2X2", {{0, 0}, {1, 0}, {0, 1}, {1, 1}}), 0
    });
    katalogStatkow.push_back({
        SzablonStatku("SPIRALA 3X3", {
            {0, 0}, {1, 0}, {2, 0},
            {2, 1}, {2, 2}, {1, 2},
            {0, 2}, {0, 1}, {1, 1}
        }), 0
    });
}

void Gra::wyczyscKatalog() {
    for (auto& poz : katalogStatkow) {
        poz.ilosc = 0;
    }
}

void Gra::ustawZestawKlasyczny() {
    wyczyscKatalog();
    katalogStatkow[0].ilosc = 4;
    katalogStatkow[1].ilosc = 3;
    katalogStatkow[2].ilosc = 2;
    katalogStatkow[3].ilosc = 1;
}

void Gra::ustawZestawTaktyczny() {
    wyczyscKatalog();
    katalogStatkow[0].ilosc = 2;
    katalogStatkow[1].ilosc = 2;
    katalogStatkow[4].ilosc = 2;
    katalogStatkow[6].ilosc = 1;
    katalogStatkow[7].ilosc = 1;
}

int Gra::obliczLacznaLiczbeStatkow() const {
    int suma = 0;
    for (const auto& poz : katalogStatkow) {
        suma += poz.ilosc;
    }
    return suma;
}

int Gra::obliczLacznaLiczbePol() const {
    int suma = 0;
    for (const auto& poz : katalogStatkow) {
        suma += poz.ilosc * poz.szablon.getRozmiar();
    }
    return suma;
}

void Gra::przejdzDoKonfiguracji() {
    czlowiek->resetujStan();
    komputer->resetujStan();
    stan = StanGry::KonfiguracjaFloty;
    komunikatStatusu = "WYBIERZ SKLAD FLOTY (KLASYCZNE, UKOSNE, KWADRATY, SPIRALE)";
}

void Gra::rozpocznijBitweZKonfiguracji() {
    wybranaFlota.clear();
    for (const auto& poz : katalogStatkow) {
        for (int i = 0; i < poz.ilosc; ++i) {
            wybranaFlota.push_back(poz.szablon);
        }
    }
    if (wybranaFlota.empty()) return;

    czlowiek->resetujStan();
    komputer->resetujStan();
    komputer->rozmiescStatki(wybranaFlota);

    indeksAktualnegoStatku = 0;
    aktualnyObrot = Obrot::Kat0;
    stan = StanGry::Rozstawianie;
    komunikatStatusu = "ROZSTAW FLOTE (LPM: POSTAW, PPM/R: OBROC 90 ST.) LUB KLIKNIJ LOSUJ";
}

void Gra::wyczyscRozstawienieGracza() {
    czlowiek->getPlansza().wyczysc();
    indeksAktualnegoStatku = 0;
    aktualnyObrot = Obrot::Kat0;
    komunikatStatusu = "WYCZYSZCZONO PLANSZE - ROZSTAW STATKI PONOWNIE";
}

void Gra::uruchom() {
    sf::Clock zegar;
    while (okno.isOpen()) {
        float dt = zegar.restart().asSeconds();
        obsluzZdarzenia();
        aktualizuj(dt);
        rysuj();
    }
}

std::optional<Wspolrzedne> Gra::pobierzPolePodMysza(float poczatekX, float poczatekY) const {
    sf::Vector2i mysz = sf::Mouse::getPosition(okno);
    float relX = static_cast<float>(mysz.x) - poczatekX;
    float relY = static_cast<float>(mysz.y) - poczatekY;

    if (relX >= 0.0f && relX < Plansza::ROZMIAR * ROZMIAR_KOMORKI &&
        relY >= 0.0f && relY < Plansza::ROZMIAR * ROZMIAR_KOMORKI) {
        return Wspolrzedne{
            static_cast<int>(relX / ROZMIAR_KOMORKI),
            static_cast<int>(relY / ROZMIAR_KOMORKI)
        };
    }
    return std::nullopt;
}

void Gra::obsluzKlikniecieKonfiguracji(sf::Vector2f klikPozycja) {
    for (size_t i = 0; i < katalogStatkow.size(); ++i) {
        int kol = static_cast<int>(i % 2);
        int wiersz = static_cast<int>(i / 2);
        float cardX = 55.0f + kol * 485.0f;
        float cardY = 100.0f + wiersz * 112.0f;

        sf::FloatRect btnMinus(cardX + 315.0f, cardY + 31.0f, 36.0f, 36.0f);
        sf::FloatRect btnPlus(cardX + 395.0f, cardY + 31.0f, 36.0f, 36.0f);

        if (btnMinus.contains(klikPozycja)) {
            if (katalogStatkow[i].ilosc > 0) {
                --katalogStatkow[i].ilosc;
            }
            return;
        }

        if (btnPlus.contains(klikPozycja)) {
            int noweStatki = obliczLacznaLiczbeStatkow() + 1;
            int nowePola = obliczLacznaLiczbePol() + katalogStatkow[i].szablon.getRozmiar();
            if (noweStatki <= MAKS_STATKOW && nowePola <= MAKS_POL_FLOTY) {
                ++katalogStatkow[i].ilosc;
            }
            return;
        }
    }

    sf::FloatRect btnKlasyczna(55.0f, 585.0f, 175.0f, 44.0f);
    sf::FloatRect btnTaktyczna(245.0f, 585.0f, 175.0f, 44.0f);
    sf::FloatRect btnWyczysc(435.0f, 585.0f, 155.0f, 44.0f);
    sf::FloatRect btnStart(745.0f, 585.0f, 240.0f, 44.0f);

    if (btnKlasyczna.contains(klikPozycja)) {
        ustawZestawKlasyczny();
    } else if (btnTaktyczna.contains(klikPozycja)) {
        ustawZestawTaktyczny();
    } else if (btnWyczysc.contains(klikPozycja)) {
        wyczyscKatalog();
    } else if (btnStart.contains(klikPozycja) && obliczLacznaLiczbeStatkow() > 0) {
        rozpocznijBitweZKonfiguracji();
    }
}

void Gra::obsluzZdarzenia() {
    sf::Event zdarzenie;
    while (okno.pollEvent(zdarzenie)) {
        if (zdarzenie.type == sf::Event::Closed) {
            okno.close();
        }

        if (zdarzenie.type == sf::Event::KeyPressed && zdarzenie.key.code == sf::Keyboard::R) {
            if (stan == StanGry::Rozstawianie) {
                aktualnyObrot = nastepnyObrot(aktualnyObrot);
            }
        }

        if (zdarzenie.type == sf::Event::MouseButtonPressed) {
            sf::Vector2f klikPozycja(
                static_cast<float>(zdarzenie.mouseButton.x),
                static_cast<float>(zdarzenie.mouseButton.y)
            );

            if (zdarzenie.mouseButton.button == sf::Mouse::Right && stan == StanGry::Rozstawianie) {
                aktualnyObrot = nastepnyObrot(aktualnyObrot);
            }

            if (zdarzenie.mouseButton.button == sf::Mouse::Left) {
                if (stan == StanGry::KonfiguracjaFloty) {
                    obsluzKlikniecieKonfiguracji(klikPozycja);
                    continue;
                }

                // Przycisk NOWA GRA (wraca do kreatora floty)
                sf::FloatRect btnNowaGra(821.0f, 575.0f, 164.0f, 44.0f);
                if (btnNowaGra.contains(klikPozycja)) {
                    przejdzDoKonfiguracji();
                    continue;
                }

                if (stan == StanGry::Rozstawianie) {
                    sf::FloatRect btnObroc(325.0f, 575.0f, 165.0f, 44.0f);
                    sf::FloatRect btnLosuj(502.0f, 575.0f, 145.0f, 44.0f);
                    sf::FloatRect btnWyczyscPlansze(659.0f, 575.0f, 150.0f, 44.0f);

                    if (btnObroc.contains(klikPozycja)) {
                        aktualnyObrot = nastepnyObrot(aktualnyObrot);
                        continue;
                    }
                    if (btnLosuj.contains(klikPozycja)) {
                        czlowiek->rozmiescStatki(wybranaFlota);
                        indeksAktualnegoStatku = wybranaFlota.size();
                        stan = StanGry::TuraGracza;
                        komunikatStatusu = "FLOTA GOTOWA! TWOJA TURA - WYBIERZ CEL NA RADARZE";
                        continue;
                    }
                    if (btnWyczyscPlansze.contains(klikPozycja)) {
                        wyczyscRozstawienieGracza();
                        continue;
                    }

                    auto pole = pobierzPolePodMysza(LEWA_PLANSZA_X, PLANSZA_Y);
                    if (pole.has_value() && indeksAktualnegoStatku < wybranaFlota.size()) {
                        const auto& szablon = wybranaFlota[indeksAktualnegoStatku];
                        if (czlowiek->getPlansza().dodajStatek(*pole, szablon, aktualnyObrot)) {
                            ++indeksAktualnegoStatku;
                            if (indeksAktualnegoStatku >= wybranaFlota.size()) {
                                stan = StanGry::TuraGracza;
                                komunikatStatusu = "FLOTA ROZSTAWIONA! TWOJA TURA - ODDAJ STRZAL";
                            }
                        }
                    }
                } else if (stan == StanGry::TuraGracza) {
                    auto klikPole = pobierzPolePodMysza(PRAWA_PLANSZA_X, PLANSZA_Y);
                    auto cel = czlowiek->wybierzCel(komputer->getPlansza(), klikPole);

                    if (cel.has_value()) {
                        WynikStrzalu wynik = komputer->getPlansza().przyjmijStrzal(*cel);
                        czlowiek->zarejestrujWynikStrzalu(wynik);
                        czlowiek->powiadomOWyniku(*cel, wynik);

                        if (komputer->getPlansza().czyWszystkieZatopione()) {
                            stan = StanGry::KoniecGry;
                            komunikatStatusu = "ZWYCIESTWO! CALA FLOTA PRZECIWNIKA ZATOPIONA!";
                        } else if (wynik == WynikStrzalu::Pudlo) {
                            stan = StanGry::TuraKomputera;
                            licznikCzasuAI = 0.45f;
                            komunikatStatusu = "PUDLO! TURA PRZECIWNIKA...";
                        } else if (wynik == WynikStrzalu::Trafiony) {
                            komunikatStatusu = "TRAFIONY! MASZ DODATKOWY STRZAL";
                        } else if (wynik == WynikStrzalu::Zatopiony) {
                            komunikatStatusu = "TRAFIONY I ZATOPIONY! DODATKOWY STRZAL";
                        }
                    }
                }
            }
        }
    }
}

void Gra::aktualizuj(float dt) {
    if (stan != StanGry::TuraKomputera) return;

    licznikCzasuAI -= dt;
    if (licznikCzasuAI <= 0.0f) {
        auto cel = komputer->wybierzCel(czlowiek->getPlansza(), std::nullopt);
        if (cel.has_value()) {
            WynikStrzalu wynik = czlowiek->getPlansza().przyjmijStrzal(*cel);
            komputer->zarejestrujWynikStrzalu(wynik);
            komputer->powiadomOWyniku(*cel, wynik);

            if (czlowiek->getPlansza().czyWszystkieZatopione()) {
                stan = StanGry::KoniecGry;
                komunikatStatusu = "PORAZKA! KOMPUTER ZATOPIL TWOJA FLOTE";
            } else if (wynik == WynikStrzalu::Pudlo) {
                stan = StanGry::TuraGracza;
                komunikatStatusu = "PRZECIWNIK SPUDLOWAL! TWOJA TURA";
            } else {
                licznikCzasuAI = 0.45f;
                komunikatStatusu = "PRZECIWNIK TRAFIL! ODDAJE KOLEJNY STRZAL...";
            }
        }
    }
}

void Gra::rysujKrzyzyk(float px, float py, float rozmiar, sf::Color kolor) {
    sf::RectangleShape ramie(sf::Vector2f(rozmiar * 0.85f, 3.5f));
    ramie.setFillColor(kolor);
    ramie.setOrigin(rozmiar * 0.425f, 1.75f);
    ramie.setPosition(px + rozmiar / 2.0f, py + rozmiar / 2.0f);

    ramie.setRotation(45.0f);
    okno.draw(ramie);
    ramie.setRotation(-45.0f);
    okno.draw(ramie);
}

void Gra::rysujPlansze(const Plansza& plansza, float poczatekX, float poczatekY, bool ukryjStatki, const std::string& tytul) {
    Czcionka::rysujTekst(okno, tytul, poczatekX, poczatekY - 62.0f, 2.5f, sf::Color(225, 240, 245));
    std::string licznik = "AKTYWNE JEDNOSTKI: " +
                          std::to_string(plansza.getLiczbaPozostalychStatkow()) + "/" +
                          std::to_string(plansza.getLiczbaWszystkichStatkow());
    Czcionka::rysujTekst(okno, licznik, poczatekX, poczatekY - 38.0f, 1.6f, sf::Color(110, 195, 185));

    sf::RectangleShape obrys(sf::Vector2f(Plansza::ROZMIAR * ROZMIAR_KOMORKI + 4.0f,
                                          Plansza::ROZMIAR * ROZMIAR_KOMORKI + 4.0f));
    obrys.setPosition(poczatekX - 2.0f, poczatekY - 2.0f);
    obrys.setFillColor(sf::Color::Transparent);
    obrys.setOutlineThickness(2.0f);
    obrys.setOutlineColor(sf::Color(45, 130, 135));
    okno.draw(obrys);

    for (int i = 0; i < Plansza::ROZMIAR; ++i) {
        std::string litera(1, static_cast<char>('A' + i));
        Czcionka::rysujTekst(okno, litera, poczatekX + i * ROZMIAR_KOMORKI + 14.0f, poczatekY - 19.0f, 2.0f, sf::Color(160, 185, 195));

        std::string numer = std::to_string(i + 1);
        float przesuniecie = (i + 1 == 10) ? -32.0f : -22.0f;
        Czcionka::rysujTekst(okno, numer, poczatekX + przesuniecie, poczatekY + i * ROZMIAR_KOMORKI + 12.0f, 2.0f, sf::Color(160, 185, 195));
    }

    auto podMysza = pobierzPolePodMysza(poczatekX, poczatekY);

    for (int y = 0; y < Plansza::ROZMIAR; ++y) {
        for (int x = 0; x < Plansza::ROZMIAR; ++x) {
            float px = poczatekX + x * ROZMIAR_KOMORKI;
            float py = poczatekY + y * ROZMIAR_KOMORKI;
            StanPola stanPola = plansza.getStanPola(x, y);

            sf::Color kolorTla(16, 42, 56);
            if (stanPola == StanPola::Statek && !ukryjStatki) {
                kolorTla = sf::Color(86, 118, 134);
            } else if (stanPola == StanPola::Pudlo) {
                kolorTla = sf::Color(12, 29, 40);
            } else if (stanPola == StanPola::Trafiony) {
                kolorTla = sf::Color(210, 90, 30);
            } else if (stanPola == StanPola::Zatopiony) {
                kolorTla = sf::Color(150, 28, 36);
            }

            sf::RectangleShape komorka(sf::Vector2f(ROZMIAR_KOMORKI - 1.0f, ROZMIAR_KOMORKI - 1.0f));
            komorka.setPosition(px, py);
            komorka.setFillColor(kolorTla);
            komorka.setOutlineThickness(1.0f);
            komorka.setOutlineColor(sf::Color(30, 74, 92));
            okno.draw(komorka);

            if (stanPola == StanPola::Statek && !ukryjStatki) {
                sf::RectangleShape kadlub(sf::Vector2f(ROZMIAR_KOMORKI - 9.0f, ROZMIAR_KOMORKI - 9.0f));
                kadlub.setPosition(px + 4.5f, py + 4.5f);
                kadlub.setFillColor(sf::Color(115, 150, 168));
                okno.draw(kadlub);
            }

            if (stanPola == StanPola::Pudlo) {
                sf::CircleShape kropka(4.5f);
                kropka.setOrigin(4.5f, 4.5f);
                kropka.setPosition(px + ROZMIAR_KOMORKI / 2.0f, py + ROZMIAR_KOMORKI / 2.0f);
                kropka.setFillColor(sf::Color(70, 175, 195));
                okno.draw(kropka);
            } else if (stanPola == StanPola::Trafiony || stanPola == StanPola::Zatopiony) {
                rysujKrzyzyk(px, py, ROZMIAR_KOMORKI, sf::Color::White);
            }

            if (ukryjStatki && stan == StanGry::TuraGracza && podMysza.has_value() &&
                podMysza->x == x && podMysza->y == y && !plansza.czyBylStrzal(*podMysza)) {
                sf::RectangleShape celownik(sf::Vector2f(ROZMIAR_KOMORKI - 5.0f, ROZMIAR_KOMORKI - 5.0f));
                celownik.setPosition(px + 2.5f, py + 2.5f);
                celownik.setFillColor(sf::Color(255, 215, 0, 35));
                celownik.setOutlineThickness(2.0f);
                celownik.setOutlineColor(sf::Color(255, 215, 0));
                okno.draw(celownik);
            }
        }
    }
}

void Gra::rysujPodgladStatku() {
    if (stan != StanGry::Rozstawianie || indeksAktualnegoStatku >= wybranaFlota.size()) return;

    auto pole = pobierzPolePodMysza(LEWA_PLANSZA_X, PLANSZA_Y);
    if (!pole.has_value()) return;

    const auto& szablon = wybranaFlota[indeksAktualnegoStatku];
    bool poprawny = czlowiek->getPlansza().czyMoznaPostawic(*pole, szablon, aktualnyObrot);
    sf::Color kolor = poprawny ? sf::Color(46, 204, 113, 165) : sf::Color(231, 76, 60, 165);

    for (const auto& seg : szablon.pobierzObroconeSegmenty(aktualnyObrot)) {
        int nx = pole->x + seg.x;
        int ny = pole->y + seg.y;
        if (czlowiek->getPlansza().czyWGranicach(nx, ny)) {
            sf::RectangleShape podglad(sf::Vector2f(ROZMIAR_KOMORKI - 4.0f, ROZMIAR_KOMORKI - 4.0f));
            podglad.setPosition(LEWA_PLANSZA_X + nx * ROZMIAR_KOMORKI + 2.0f,
                                PLANSZA_Y + ny * ROZMIAR_KOMORKI + 2.0f);
            podglad.setFillColor(kolor);
            okno.draw(podglad);
        }
    }
}

void Gra::rysujPrzycisk(sf::FloatRect obszar, const std::string& tekst, sf::Color kolorBazowy) {
    sf::Vector2i mysz = sf::Mouse::getPosition(okno);
    bool najechany = obszar.contains(static_cast<float>(mysz.x), static_cast<float>(mysz.y));

    sf::Color kolor = najechany
        ? sf::Color(
              static_cast<sf::Uint8>(std::min(255, kolorBazowy.r + 30)),
              static_cast<sf::Uint8>(std::min(255, kolorBazowy.g + 30)),
              static_cast<sf::Uint8>(std::min(255, kolorBazowy.b + 30)))
        : kolorBazowy;

    sf::RectangleShape tlo(sf::Vector2f(obszar.width, obszar.height));
    tlo.setPosition(obszar.left, obszar.top);
    tlo.setFillColor(kolor);
    tlo.setOutlineThickness(2.0f);
    tlo.setOutlineColor(sf::Color(180, 210, 220));
    okno.draw(tlo);

    float skala = 2.0f;
    float szerTekstu = Czcionka::obliczSzerokosc(tekst, skala);
    float wysTekstu = 7.0f * skala;

    Czcionka::rysujTekst(
        okno,
        tekst,
        obszar.left + (obszar.width - szerTekstu) / 2.0f,
        obszar.top + (obszar.height - wysTekstu) / 2.0f,
        skala,
        sf::Color::White
    );
}

void Gra::rysujStatystykiKoncowe() {
    sf::RectangleShape panel(sf::Vector2f(740.0f, 54.0f));
    panel.setPosition(55.0f, 570.0f);
    panel.setFillColor(sf::Color(14, 30, 42));
    panel.setOutlineThickness(1.5f);
    panel.setOutlineColor(sf::Color(45, 130, 135));
    okno.draw(panel);

    std::string statyGracza = "TY: " + std::to_string(czlowiek->getOddaneStrzaly()) +
                              " STRZALOW (TRAFIONE: " + std::to_string(czlowiek->getCelneStrzaly()) +
                              ", CELNOSC: " + std::to_string(czlowiek->getCelnoscProcent()) + " PROC.)";

    std::string statyKomputera = "KOMPUTER: " + std::to_string(komputer->getOddaneStrzaly()) +
                                 " STRZALOW (TRAFIONE: " + std::to_string(komputer->getCelneStrzaly()) +
                                 ", CELNOSC: " + std::to_string(komputer->getCelnoscProcent()) + " PROC.)";

    Czcionka::rysujTekst(okno, statyGracza, 70.0f, 579.0f, 1.7f, sf::Color(110, 220, 195));
    Czcionka::rysujTekst(okno, statyKomputera, 70.0f, 603.0f, 1.7f, sf::Color(245, 205, 75));
}

void Gra::rysujEkranKonfiguracji() {
    for (size_t i = 0; i < katalogStatkow.size(); ++i) {
        int kol = static_cast<int>(i % 2);
        int wiersz = static_cast<int>(i / 2);
        float cardX = 55.0f + kol * 485.0f;
        float cardY = 100.0f + wiersz * 112.0f;

        sf::RectangleShape karta(sf::Vector2f(445.0f, 98.0f));
        karta.setPosition(cardX, cardY);
        karta.setFillColor(sf::Color(16, 36, 48));
        karta.setOutlineThickness(2.0f);
        karta.setOutlineColor(katalogStatkow[i].ilosc > 0
                                  ? sf::Color(65, 175, 165)
                                  : sf::Color(35, 75, 92));
        okno.draw(karta);

        float miniRozmiar = 15.0f;
        float podgladX = cardX + 16.0f;
        float podgladY = cardY + 18.0f;
        for (const auto& seg : katalogStatkow[i].szablon.getBazoweSegmenty()) {
            sf::RectangleShape kafel(sf::Vector2f(miniRozmiar - 2.0f, miniRozmiar - 2.0f));
            kafel.setPosition(podgladX + seg.x * miniRozmiar, podgladY + seg.y * miniRozmiar);
            kafel.setFillColor(sf::Color(115, 185, 195));
            okno.draw(kafel);
        }

        Czcionka::rysujTekst(okno, katalogStatkow[i].szablon.getNazwa(),
                             cardX + 95.0f, cardY + 24.0f, 2.0f, sf::Color(230, 245, 250));
        std::string opisPol = "ROZMIAR: " + std::to_string(katalogStatkow[i].szablon.getRozmiar()) + " POL";
        Czcionka::rysujTekst(okno, opisPol,
                             cardX + 95.0f, cardY + 52.0f, 1.6f, sf::Color(135, 175, 185));

        rysujPrzycisk({cardX + 315.0f, cardY + 31.0f, 36.0f, 36.0f}, "-", sf::Color(145, 50, 55));

        std::string iloscStr = std::to_string(katalogStatkow[i].ilosc);
        float szerLiczby = Czcionka::obliczSzerokosc(iloscStr, 2.4f);
        Czcionka::rysujTekst(okno, iloscStr,
                             cardX + 373.0f - szerLiczby / 2.0f,
                             cardY + 40.0f, 2.4f, sf::Color(245, 205, 75));

        rysujPrzycisk({cardX + 395.0f, cardY + 31.0f, 36.0f, 36.0f}, "+", sf::Color(35, 135, 95));
    }

    int lacznieStatkow = obliczLacznaLiczbeStatkow();
    int laczniePol = obliczLacznaLiczbePol();
    std::string podsumowanie = "WYBRANO STATKOW: " + std::to_string(lacznieStatkow) + "/" + std::to_string(MAKS_STATKOW) +
                               "   ZAJETE POLA: " + std::to_string(laczniePol) + "/" + std::to_string(MAKS_POL_FLOTY);
    Czcionka::rysujTekst(okno, podsumowanie, 55.0f, 556.0f, 1.9f, sf::Color(145, 215, 205));

    rysujPrzycisk({55.0f, 585.0f, 175.0f, 44.0f}, "KLASYCZNA", sf::Color(40, 82, 102));
    rysujPrzycisk({245.0f, 585.0f, 175.0f, 44.0f}, "TAKTYCZNA", sf::Color(40, 82, 102));
    rysujPrzycisk({435.0f, 585.0f, 155.0f, 44.0f}, "WYCZYSC", sf::Color(120, 55, 55));

    sf::Color kolorStart = (lacznieStatkow > 0) ? sf::Color(32, 145, 95) : sf::Color(65, 75, 80);
    rysujPrzycisk({745.0f, 585.0f, 240.0f, 44.0f}, "ROZPOCZNIJ", kolorStart);
}

void Gra::rysuj() {
    okno.clear(sf::Color(10, 20, 28));

    sf::RectangleShape naglowek(sf::Vector2f(static_cast<float>(SZEROKOSC_OKNA), 74.0f));
    naglowek.setFillColor(sf::Color(7, 14, 20));
    okno.draw(naglowek);

    sf::RectangleShape liniaNaglowka(sf::Vector2f(static_cast<float>(SZEROKOSC_OKNA), 2.0f));
    liniaNaglowka.setPosition(0.0f, 74.0f);
    liniaNaglowka.setFillColor(sf::Color(45, 130, 135));
    okno.draw(liniaNaglowka);

    Czcionka::rysujTekst(okno, "STATKI // SYSTEM TAKTYCZNY", 35.0f, 14.0f, 3.0f, sf::Color(95, 215, 205));
    Czcionka::rysujTekst(okno, komunikatStatusu, 35.0f, 46.0f, 2.0f, sf::Color(245, 205, 75));

    if (stan == StanGry::KonfiguracjaFloty) {
        rysujEkranKonfiguracji();
        okno.display();
        return;
    }

    rysujPlansze(czlowiek->getPlansza(), LEWA_PLANSZA_X, PLANSZA_Y, false, "TWOJA FLOTA");
    rysujPlansze(komputer->getPlansza(), PRAWA_PLANSZA_X, PLANSZA_Y, stan != StanGry::KoniecGry, "RADAR PRZECIWNIKA");
    rysujPodgladStatku();

    if (stan == StanGry::Rozstawianie && indeksAktualnegoStatku < wybranaFlota.size()) {
        std::string info = "USTAW: " + wybranaFlota[indeksAktualnegoStatku].getNazwa();
        Czcionka::rysujTekst(okno, info, 55.0f, 590.0f, 1.8f, sf::Color(225, 240, 245));

        rysujPrzycisk({325.0f, 575.0f, 165.0f, 44.0f}, "OBROC [R]", sf::Color(36, 78, 96));
        rysujPrzycisk({502.0f, 575.0f, 145.0f, 44.0f}, "LOSUJ", sf::Color(32, 135, 92));
        rysujPrzycisk({659.0f, 575.0f, 150.0f, 44.0f}, "WYCZYSC", sf::Color(135, 95, 35));
    } else if (stan == StanGry::KoniecGry) {
        rysujStatystykiKoncowe();
    } else {
        Czcionka::rysujTekst(okno, "LEGENDA: [O] PUDLO   [X] TRAFIENIE", 75.0f, 590.0f, 2.0f, sf::Color(140, 170, 180));
    }

    rysujPrzycisk({821.0f, 575.0f, 164.0f, 44.0f}, "NOWA GRA", sf::Color(165, 45, 50));

    okno.display();
}