// Zadanie 2: co sie dzieje przy konstrukcji obiektu przez kopiowanie,
// gdy klasa ma pole wskaznikowe, a NIE ma wlasnego konstruktora kopiujacego.
//
// WNIOSKI (takie same problemy jak przy przypisaniu z Przykladu 3):
// 1. Domyslny konstruktor kopiujacy kopiuje tylko wartosc wskaznika (kopia
// plytka),
//    wiec v1 i v2 wskazuja na TA SAMA tablice w pamieci (ten sam adres).
// 2. Zmiana v2.setCoef(100, 0) zmienia tez v1.
// 3. Na koncu main oba destruktory zwalniaja ten sam adres -> podwojne
// zwolnienie pamieci. Program konczy sie bledem:
//      Linux (g++):        "free(): double free detected in tcache 2" + Aborted
//      Windows (Visual S.): okno "Debug Assertion Failed" / blad sterty
// 4. sizeof(VektorNd) == 16 (na 64 bit): wskaznik 8 B + int 4 B + 4 B
// wyrownania.

#include <iostream>
using namespace std;

class VektorNd {
  double *_liczby; // pole ze wskaznikiem liczb
  int _wymiar;     // wymiar wektora
public:
  VektorNd(const double liczby[], int wymiar) { // konstruktor
    _liczby = new double[wymiar];
    _wymiar = wymiar;
    for (int i = 0; i < _wymiar; i++) _liczby[i] = liczby[i];
  }
  ~VektorNd() {
    cout << "zwalniam pamiec pod adresem: " << _liczby << endl;
    delete[] _liczby;
  }
  void getCoefs(double liczby[]) {
    for (int i = 0; i < _wymiar; i++) liczby[i] = _liczby[i];
  }
  void setCoef(double wartosc, int index) {
    _liczby[index] = wartosc;
  }
  double *adresDanych() {
    return _liczby;
  } // pomocnicza - do pokazania adresu tablicy
};

void wypisz(double tab[], int rozmiar) {
  for (int i = 0; i < rozmiar; i++) cout << tab[i] << '\t';
  cout << endl;
}

int main() {
  const double wartosci[] = { 1, 2, 3 };
  VektorNd v1(wartosci, 3);
  cout << "sizeof v1 = " << sizeof v1 << endl;
  VektorNd v2(v1); // konstrukcja przez kopiowanie (domyslny konstr. kopiujacy)

  cout << "adres tablicy v1: " << v1.adresDanych() << endl;
  cout << "adres tablicy v2: " << v2.adresDanych() << "  <- ten sam!" << endl;

  double l[3];
  cout << "v1: ";
  v1.getCoefs(l);
  wypisz(l, 3);
  cout << "v2: ";
  v2.getCoefs(l);
  wypisz(l, 3);

  v2.setCoef(100.0, 0); // zmieniamy TYLKO v2...
  cout << "po v2.setCoef(100, 0):" << endl;
  cout << "v1: ";
  v1.getCoefs(l);
  wypisz(l, 3); // ...a zmienil sie tez v1
  cout << "v2: ";
  v2.getCoefs(l);
  wypisz(l, 3);

  cout << "koniec main - zaraz destruktory zwolnia TEN SAM adres dwa razy:"
       << endl;
  return 0;
}
