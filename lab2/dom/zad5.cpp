// Zadanie 5: operator << jako funkcja zaprzyjazniona (friend).
//
// Metoda wypisz jest PRYWATNA. Zewnetrzna funkcja operator<< moze ja wywolac
// tylko dlatego, ze klasa deklaruje ja jako friend.
//
// Jak sprawdzic Zadanie 5:
//   normalnie:              g++ zad5.cpp -o zad5          -> kompiluje sie i
//   dziala bez deklaracji friend:  g++ -DBEZ_FRIEND zad5.cpp     -> BLAD
//   KOMPILACJI (albo po prostu zakomentuj linie z "friend" ponizej)
//
// Komunikat bledu z g++ wyglada tak:
//   error: 'void VektorNd::wypisz(std::ostream&)' is private within this
//   context
// W Visual Studio:
//   error C2248: 'VektorNd::wypisz': cannot access private member declared in
//   class 'VektorNd'
//
// Wniosek: operator<< musi byc funkcja poza klasa (lewym operandem jest
// ostream, a nie nasz obiekt), wiec zeby mial dostep do prywatnych skladowych,
// klasa musi go "zaprzyjaznic".

#include <fstream>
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
  VektorNd(const VektorNd &oryginal) {
    _liczby = new double[oryginal._wymiar];
    _wymiar = oryginal._wymiar;
    for (int i = 0; i < _wymiar; i++) _liczby[i] = oryginal._liczby[i];
  }
  VektorNd &operator=(const VektorNd &right) {
    if (_wymiar != right._wymiar) {
      delete[] _liczby;
      _liczby = new double[right._wymiar];
      _wymiar = right._wymiar;
    }
    for (int i = 0; i < _wymiar; i++) _liczby[i] = right._liczby[i];
    return *this;
  }
  ~VektorNd() {
    delete[] _liczby;
  }

private: // modyfikator dodany zeby zademonstrowac idee friend
  void wypisz(ostream &out = cout) {
    out << "|----------BEGIN------------------------------|" << endl;
    out << "Jestem wektorem pod adresem: " << this << endl;
    out << "Moj wymiar to: " << _wymiar << endl;
    out << "A elementy:" << endl;
    for (int i = 0; i < _wymiar; i++)
      out << "[" << i << "] = \t" << _liczby[i] << endl;
    out << "|-----------END-------------------------------|" << endl;
  }

#ifndef BEZ_FRIEND
  // wewnatrz klasy deklarujemy zaprzyjaznienie
  friend ostream &operator<<(ostream &left, VektorNd &right);
#endif
};

ostream &operator<<(ostream &left, VektorNd &right) {
  right.wypisz(left); // wolno, bo operator jest friend
  return left;        // zwracamy strumien, zeby dzialalo cout << a << b;
}

int main() {
  const double wartosci[] = { 1, 2, 3 };
  VektorNd v1(wartosci, 3);
  ofstream file("plik.txt"); // w PDF: "C:\\plik.txt"
  file << v1;                // zapis do pliku
  cout << v1;                // ta sama skladnia na ekran
  // v1.wypisz();            // nie wolno - metoda wypisz jest prywatna
  return 0;
}
