#include <print>
#include <variant>
#include <iostream>
#include <algorithm>
#include <memory>
#include <RandomNameGenerator.hpp>
#include <RandomTraitGenerator.hpp>

// Moje limity
const int LIMIT_P = 50;
const int LIMIT_K = 10;
const double WARUNEK_ZWYCIESTWA = 1000000.00;
const double POCZATKOWA_GOTOWKA = 50000.00;

// Wartosc spolki do kredytu
const int M = 3;
const int N = 6;
const int X = 24;

const int CI = 5;
const int CMag = 5;
const int CMkt = 5;
const int CR = 5;

const double WynI = 500.00;
const double WynMag = 500.00;
const double WynMkt = 500.00;
const double WynR = 500.00;


class Pracownik {
public:
   Pracownik() : imie_(getRandomName()) {}

protected:
  std::string imie_;
};

class Inzynier : public Pracownik {
private:
 std::string wydzial_;

public:
  Inzynier() : wydzial_(getRandomFaculty()) {}
  void drukuj_pracownika() const { std::println("{}, {}", imie_, wydzial_); }
};

class Magazynier : public Pracownik {
private:
 bool wozek_;

public:
  Magazynier() : wozek_(getRandomForkliftLicense()) {}
  void drukuj_pracownika() const { std::println("{}, uprawnienia na wozek: {}", imie_, wozek_); }
};

class Marketer : public Pracownik {
private:
 int followy_;

public:
  Marketer() : followy_(getRandomFollowers()) {}
  void drukuj_pracownika() const { std::println("{}, followy: {}", imie_, followy_); }
};

class Robotnik : public Pracownik {
private:
 double but_;

public:
  Robotnik() : but_(getRandomShoeSize()) {}
  void drukuj_pracownika() const { std::println("{}, but: {}", imie_, but_); }
};

struct PrinterPracownikow
{
    void operator()(const Inzynier& k) { k.drukuj_pracownika(); }
    void operator()(const Magazynier& k) { k.drukuj_pracownika(); }
    void operator()(const Marketer& k) { k.drukuj_pracownika(); }
    void operator()(const Robotnik& k) { k.drukuj_pracownika(); }
    void operator()(std::monostate) {}
};


class Kredyt {
private:
    bool aktywny_ = false;
    int miesiace_do_splaty_ = 0;
    double kwota_calkowita_do_splaty_ = 0.0;
    double rata_ = 0.0;

public:
    // Domyślny konstruktor dla "pustego" slotu w tablicy
    Kredyt() = default; 

    // Konstruktor, który tworzy i konfiguruje nowy, aktywny kredyt!
    Kredyt(double kwota_pozyczki, int miesiace) {
        if (kwota_pozyczki <= 0 || miesiace <= 0) {
            // Nie tworzymy niepoprawnego kredytu
            return;
        }

        double stopa_procentowa = 0.0;
        // 1-6(5%), 7-12(10%), 13-18(20%), 19-24(30%)
        if (miesiace >= 1 && miesiace <= 6) stopa_procentowa = 0.05;
        else if (miesiace >= 7 && miesiace <= 12) stopa_procentowa = 0.10;
        else if (miesiace >= 13 && miesiace <= 18) stopa_procentowa = 0.20;
        else if (miesiace >= 19 && miesiace <= 24) stopa_procentowa = 0.30;

        aktywny_ = true;
        miesiace_do_splaty_ = miesiace;
        kwota_calkowita_do_splaty_ = kwota_pozyczki * (1.0 + stopa_procentowa);
        rata_ = kwota_calkowita_do_splaty_ / miesiace_do_splaty_;
    }

    // Metoda wywoływana co turę, aby zapłacić ratę
    double splacRate() {
        if (!aktywny_) {
            return 0.0;
        }
        
        miesiace_do_splaty_--;
        
        if (miesiace_do_splaty_ == 0) {
            aktywny_ = false;
            rata_ = 0.0;
            kwota_calkowita_do_splaty_ = 0.0;
        }
        
        return rata_;
    }

    // "Gettery" - metody do odczytu prywatnych pól
    bool isAktywny() const { return aktywny_; }
    double getRata() const { return rata_; }
    double getPozostaleZadluzenie() const {
        // Pozostałe zadłużenie to miesięczna rata * liczba pozostałych miesięcy
        return rata_ * miesiace_do_splaty_;
    }
};

class Firma {
public:

  bool& gra_trwa_;
  double& siano_;
  double Zadluzenie_ = 0.0;
  std::unique_ptr<Kredyt[]> tablica_kredytow;
  std::unique_ptr<double[]> historia_przych;
  int indeks_historii = 0;
  double wartosc_spolki = 0.0;

  Firma(double& siano, bool& gra_trwa) : siano_(siano), gra_trwa_(gra_trwa) {
        historia_przych = std::make_unique<double[]>(N);
        tablica_kredytow = std::make_unique<Kredyt[]>(LIMIT_K);
  }

  void Bierz_kredyt(double podana_kwota, int podane_miesiace) {

        // 4. Znalezienie wolnego miejsca w tablicy
        int wolny_indeks = -1;
        for (int i = 0; i < LIMIT_K; ++i) {
            if (!tablica_kredytow[i].isAktywny()) {
                wolny_indeks = i;
                break;
            }
        }

        if (wolny_indeks == -1) {
            std::println("Nie można wziąć więcej kredytów! Osiągnięto limit {} aktywnych pożyczek.", LIMIT_K);
            return;
        }

        // 1. Walidacja danych wejściowych
        while (podane_miesiace > X || podane_miesiace <= 0) {
            std::println("Nieprawidłowy czas spłaty (musi być między 1 a {} miesięcy). Podaj nową wartość:", X);
            std::cin >> podane_miesiace;
        }

        // 2. Obliczenie potencjalnego nowego zadłużenia
        Kredyt potencjalny_kredyt(podana_kwota, podane_miesiace);
        double przyszle_zadluzenie = Zadluzenie_ + potencjalny_kredyt.getPozostaleZadluzenie();

        // 3. Sprawdzenie warunku: czy nas stać na taki kredyt?
        if (przyszle_zadluzenie > M * wartosc_spolki) {
            std::println("Nie można wziąć kredytu. Twoje zadłużenie ({:.2f}) przekroczyłoby dopuszczalny limit ({:.2f}) o kwotę ({:.2f}).", 
                         przyszle_zadluzenie, M * wartosc_spolki, przyszle_zadluzenie - M * wartosc_spolki);
            std::println("W celu wzięcia poprawnego kredytu, ponownie wywołaj komendę kred i podaj inne jego parametry");
            return;
        }

        // 5. Jeśli wszystko OK - dodajemy kredyt
        tablica_kredytow[wolny_indeks] = potencjalny_kredyt; // Przypisujemy nasz wcześniej stworzony obiekt
        siano_ += podana_kwota;
        Zadluzenie_ = przyszle_zadluzenie; // Aktualizujemy zadłużenie

        std::println("Wzięto kredyt na kwotę {:.2f} na {} miesięcy. Miesięczna rata wynosi: {:.2f}", 
                     podana_kwota, podane_miesiace, potencjalny_kredyt.getRata());
    }

  // 1 - inz, 2 - mag, 3 - mark, 4 - rob
  void koniec_tury(int* ilosc_pracownikow) {

  // Przychód
  int Produkcja = std::min(ilosc_pracownikow[3]*CR, ilosc_pracownikow[1]*CMag);
  int Sprzedaz = std::min(Produkcja, ilosc_pracownikow[2]*CMkt);
  double Przychod = Sprzedaz * (ilosc_pracownikow[0] * CI);
  std::println("Przychód w tym miesiącu: {}", Przychod);

  historia_przych[indeks_historii] = Przychod;
  indeks_historii = (indeks_historii + 1) % N;

  // Wartość spółki
  double suma_przychodow = 0.0;
  int tury_w_historii = 0;

    for (int i = 0; i < N; i++) {
      if (historia_przych[i] != 0) { // Sprawdzamy czy dany miesiąc już miał przychód
            suma_przychodow += historia_przych[i];
            tury_w_historii++;
          }
    }

    if (tury_w_historii > 0) {
        wartosc_spolki = suma_przychodow / tury_w_historii;
    } else { wartosc_spolki = 0; }

  std::println("Nowa wartość spółki: {:.2f}", wartosc_spolki);

  if(wartosc_spolki >= WARUNEK_ZWYCIESTWA) {
    std::println("Wygrałeś, twoja spółka jest warta conajmniej {:.2f}", WARUNEK_ZWYCIESTWA);
    gra_trwa_ = false;
  }

 // Dochód i płacenie rat kredytów
  double Raty = 0.0;

  for(int i = 0; i<LIMIT_K; i++) {
   Raty += tablica_kredytow[i].splacRate();
  }

  double Dochod = Przychod - ilosc_pracownikow[0]*WynI - ilosc_pracownikow[1]*WynMag - ilosc_pracownikow[2]*WynMkt -
  ilosc_pracownikow[3]*WynR - Raty;

  std::println("Dochod miesiąca wynosi: {:.2f}", Dochod);

  siano_ += Dochod;

  std::println("Posiadana ilość gotówki na nowy miesiąc: {:.2f}", siano_);

  if(siano_<0) {
    std::println("Doprowadziłeś do sytuacji, gdzie twój balans jest mniejszy od 0");
    std::println("FIRMA ZBANKRUTOWAŁA, Przegrywasz!");
    gra_trwa_ = false;
  }


// Aktualizacja Zadlużenia po spłatach kredytów
  Zadluzenie_ = 0;

  for(int i = 0; i<LIMIT_K; i++) {
    Zadluzenie_ += tablica_kredytow[i].getPozostaleZadluzenie();
  }

  std::println("KONIEC tury");

  }

};


class Gra {
public:
//Pracownicy
  int liczba_pracownikow = 4;
  int liczba_pracownikow_rodzaj[4] = {1,1,1,1};
  std::unique_ptr<std::variant<std::monostate, Inzynier, Magazynier, Marketer, Robotnik>[]> tablica_pracownikow;

  double siano_ = POCZATKOWA_GOTOWKA;
  bool gra_trwa_ = true;

  Firma firma_;

  Gra() : firma_(siano_, gra_trwa_) {
    tablica_pracownikow = std::make_unique<std::variant<std::monostate, Inzynier, Magazynier, Marketer, Robotnik>[]>(LIMIT_P);
    tablica_pracownikow[0] = Inzynier{};
    tablica_pracownikow[1] = Magazynier{};
    tablica_pracownikow[2] = Marketer{};
    tablica_pracownikow[3] = Robotnik{};

    std::println("Witamy w Grze !!");
  }

//Przetwarzanie komend
  void komenda(std::string podana_komenda) {
    if(podana_komenda=="zinz") {
      tablica_pracownikow[liczba_pracownikow] = Inzynier{};
      liczba_pracownikow = liczba_pracownikow + 1;
      liczba_pracownikow_rodzaj[0] = liczba_pracownikow_rodzaj[0] + 1;
    }
    else if(podana_komenda=="zmag") {
      tablica_pracownikow[liczba_pracownikow] = Magazynier{};
      liczba_pracownikow = liczba_pracownikow + 1;
      liczba_pracownikow_rodzaj[1] = liczba_pracownikow_rodzaj[1] + 1;
    }
    else if(podana_komenda=="zmkt") {
      tablica_pracownikow[liczba_pracownikow] = Marketer{};
      liczba_pracownikow = liczba_pracownikow + 1;
      liczba_pracownikow_rodzaj[2] = liczba_pracownikow_rodzaj[2] + 1;
    }
    else if(podana_komenda=="zrob") {
      tablica_pracownikow[liczba_pracownikow] = Robotnik{};
      liczba_pracownikow = liczba_pracownikow + 1;
      liczba_pracownikow_rodzaj[3] = liczba_pracownikow_rodzaj[3] + 1;
    }
    else if(podana_komenda=="kred") {
      double podana_kwota = 0.;
      int podane_miesiace = 0;
      std::println("Podaj kwotę kredytu:");
      std::cin >> podana_kwota;

      std::println("Podaj czas spłaty kredytu (ilość miesięcy - maksymalnie {} miesiące)", X);
      std::cin >> podana_kwota >> podane_miesiace;

      firma_.Bierz_kredyt(podana_kwota, podane_miesiace);
    }
    else if(podana_komenda=="lp") {
    std::println("Lista pracowników:");

    for(int i = 0; i < liczba_pracownikow; i++) {
      std::visit(PrinterPracownikow{}, tablica_pracownikow[i]);
    }
    }
    else if(podana_komenda=="kt") {
    firma_.koniec_tury(liczba_pracownikow_rodzaj);
    }
    else { std::println("Nie ma takiej komendy"); }
  }

  bool czyGraTrwa() const { return gra_trwa_; }
};

int main() {
  Gra Gra_w_firme{};

  while(Gra_w_firme.czyGraTrwa()) {
  std::string podana_komenda;
  std::cin >> podana_komenda;
  Gra_w_firme.komenda(podana_komenda);
  }

  return 0;
}
