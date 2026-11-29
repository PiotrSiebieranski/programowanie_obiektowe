// Zadanie 1 (+ Przyklad 1): klasa Vektor3d, sizeof, kiedy wolany jest
// konstruktor, kopiowanie i przypisanie obiektow.
//
// WNIOSKI:
// 1. sizeof v1 == 24, bo obiekt zawiera w sobie cala tablice double[3]
//    (3 * sizeof(double) = 3 * 8 = 24 bajty). Metody nie zajmuja miejsca w
//    obiekcie.
// 2. Napisany przez nas konstruktor wywoluje sie tylko dla v1 i v2 (widac
// komunikat).
//    Dla v1Kopia1(v1) i v1Kopia2 = v1 wywoluje sie domyslny konstruktor
//    kopiujacy wygenerowany przez kompilator - dlatego nie ma komunikatu.
// 3. "Vektor3d v1Kopia2 = v1;" to NIE jest przypisanie, tylko konstrukcja przez
// kopiowanie.
//    Przypisaniem jest dopiero "v1 = v2;" (obiekt v1 juz istnieje).
// 4. Po v1 = v2 kopie v1Kopia1 i v1Kopia2 dalej maja stare wartosci 1 2 3 -
//    kazdy obiekt ma wlasna tablice, wiec domyslne kopiowanie dziala tu
//    poprawnie.

#include <iostream>
using namespace std;

class Vektor3d {
  double _liczby[3]; // pole z tablica liczb
public:
  Vektor3d(double x1, double x2, double x3) { // konstruktor
    cout << "Konstruktor Vektor3d(" << x1 << ", " << x2 << ", " << x3 << ")"
         << endl;
    _liczby[0] = x1;
    _liczby[1] = x2;
    _liczby[2] = x3;
  }
  void getCoefs(double liczby[]) { // metoda publiczna
    liczby[0] = _liczby[0];
    liczby[1] = _liczby[1];
    liczby[2] = _liczby[2];
  }
};

void wypisz(double tab[], int rozmiar) {
  for (int i = 0; i < rozmiar; i++) cout << tab[i] << '\t';
  cout << endl;
}

int main() {
  Vektor3d v1(1, 2, 3); // utworzenie obiektu
  cout << "sizeof v1 = " << sizeof v1 << endl;
  Vektor3d v2(4, 5, 6);   // utworzenie obiektu
  Vektor3d v1Kopia1(v1);  // konstruktor kopiujacy
  Vektor3d v1Kopia2 = v1; // tez konstruktor kopiujacy
  double l[3];
  cout << "v1:       ";
  v1.getCoefs(l);
  wypisz(l, 3);
  cout << "v2:       ";
  v2.getCoefs(l);
  wypisz(l, 3);
  v1 = v2; // przypisanie wartosci
  cout << "po v1 = v2" << endl;
  cout << "v1:       ";
  v1.getCoefs(l);
  wypisz(l, 3);
  cout << "v1Kopia1: ";
  v1Kopia1.getCoefs(l);
  wypisz(l, 3);
  cout << "v1Kopia2: ";
  v1Kopia2.getCoefs(l);
  wypisz(l, 3);
  return 0;
}
