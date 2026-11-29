// Zadanie 3 (+ Przyklad 4 i 5): wlasny konstruktor kopiujacy i operator
// przypisania, przekazywanie przez wartosc (wypiszV1) i przez referencje
// (wypiszV2).
//
// WNIOSKI:
// 1. Przy wywolaniu wypiszV1(v1) pojawia sie komunikat "KONSTRUKTOR KOPIUJACY",
//    a adres wektora wewnatrz funkcji jest INNY niz adres v1 - to obiekt
//    tymczasowy (kopia). Po wyjsciu z funkcji ta kopia jest niszczona (widac
//    komunikat destruktora).
// 2. Przy wywolaniu wypiszV2(v1) NIE ma komunikatu konstruktora kopiujacego,
//    a adres jest taki sam jak adres v1 - funkcja pracuje na oryginale.
//    Dlatego przekazywanie przez referencje jest wydajniejsze.
// 3. Dzieki glebokiemu kopiowaniu nie ma juz problemow z Zadania 2 - kazdy
// obiekt
//    ma wlasna tablice i kazda jest zwalniana dokladnie raz.

#include <iostream>
using namespace std;

class VektorNd {
  double *_liczby;
  int _wymiar;

public:
  VektorNd(const double liczby[], int wymiar) {
    _liczby = new double[wymiar];
    _wymiar = wymiar;
    for (int i = 0; i < _wymiar; i++) _liczby[i] = liczby[i];
  }

  VektorNd(const VektorNd &oryginal) { // konstruktor kopiujacy (kopia gleboka)
    cout << ">>> KONSTRUKTOR KOPIUJACY (kopiuje obiekt " << &oryginal << " do "
         << this << ")" << endl;
    _liczby = new double[oryginal._wymiar];
    _wymiar = oryginal._wymiar;
    for (int i = 0; i < _wymiar; i++) _liczby[i] = oryginal._liczby[i];
  }

  VektorNd &operator=(const VektorNd &right) { // operator przypisania
    if (_wymiar !=
        right._wymiar) { // gdy zgodne wymiary nie trzeba realokowac pamieci
      delete[] _liczby;
      _liczby = new double[right._wymiar];
      _wymiar = right._wymiar;
    }
    for (int i = 0; i < _wymiar; i++) _liczby[i] = right._liczby[i];
    return *this;
  }
  ~VektorNd() {
    cout << "zwalniam pamiec obiektu pod adresem: " << this << endl;
    delete[] _liczby;
  }
  void getCoefs(double liczby[]) {
    for (int i = 0; i < _wymiar; i++) liczby[i] = _liczby[i];
  }
  void setCoef(double wartosc, int index) {
    _liczby[index] = wartosc;
  }
  double getCoef(int index) {
    return _liczby[index];
  }
  int getDim() {
    return _wymiar;
  }
};

void wypiszV1(VektorNd v) { // przez WARTOSC - tworzona jest kopia
  cout << "|----------BEGIN (wypiszV1, przez wartosc)----|" << endl;
  cout << "Jestem wektorem pod adresem: " << &v << endl;
  int wymiar = v.getDim();
  cout << "Moj wymiar to: " << wymiar << endl;
  cout << "A elementy:" << endl;
  for (int i = 0; i < wymiar; i++)
    cout << "[" << i << "] = \t" << v.getCoef(i) << endl;
  cout << "|-----------END-------------------------------|" << endl;
}

void wypiszV2(VektorNd &v) { // przez REFERENCJE - brak kopii
  cout << "|----------BEGIN (wypiszV2, przez referencje)-|" << endl;
  cout << "Jestem wektorem pod adresem: " << &v << endl;
  int wymiar = v.getDim();
  cout << "Moj wymiar to: " << wymiar << endl;
  cout << "A elementy:" << endl;
  for (int i = 0; i < wymiar; i++)
    cout << "[" << i << "] = \t" << v.getCoef(i) << endl;
  cout << "|-----------END-------------------------------|" << endl;
}

int main() {
  const double wartosci[] = { 1, 2, 3 };
  VektorNd v1(wartosci, 3);
  cout << "Adres v1 w main: " << &v1 << endl << endl;

  cout << "=== wywolanie wypiszV1(v1) ===" << endl;
  wypiszV1(v1);
  cout << endl << "=== wywolanie wypiszV2(v1) ===" << endl;
  wypiszV2(v1);

  // Krotki test operatora przypisania z Przykladu 4 (rozne wymiary)
  cout << endl << "=== test operatora przypisania ===" << endl;
  const double wartosci2[] = { 4, 5, 6, 7, 8, 9 };
  VektorNd v3(wartosci2, 6);
  v1 = v3;
  v1.setCoef(100.0, 0); // zmiana v1 nie zmienia v3
  cout << "v1[0] = " << v1.getCoef(0) << ", v3[0] = " << v3.getCoef(0)
       << ", wymiar v1 = " << v1.getDim() << endl
       << endl;
  return 0;
}
