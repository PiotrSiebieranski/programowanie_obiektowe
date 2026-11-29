// Zadanie 4: przeniesienie wypiszV2 do klasy jako metody wypisz(ostream& out =
// cout) oraz wypisanie wektora do pliku.
//
// WNIOSKI:
// 1. Metoda nie potrzebuje parametru z wektorem - dziala na biezacym obiekcie,
//    a jego adres to wskaznik this.
// 2. Dzieki parametrowi ostream& out = cout ta sama metoda wypisuje na ekran
//    (v1.wypisz()) albo do pliku (v1.wypisz(file)).
// 3. Po v2.setCoef(5, 0) zmienia sie tylko v2 - konstruktor kopiujacy robi
// kopie gleboka.
// 4. Plik zamyka sie sam, gdy obiekt file jest niszczony przy wyjsciu z main.
//
// Uwaga: w PDF jest sciezka "C:\\plik.txt" - na wielu komputerach zapis
// bezposrednio na C:\ wymaga uprawnien administratora, wiec tu plik powstaje w
// katalogu programu.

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

  void setCoef(double wartosc, int index) {
    _liczby[index] = wartosc;
  }

  void wypisz(ostream &out = cout) { // dawna funkcja wypiszV2 jako metoda
    out << "|----------BEGIN------------------------------|" << endl;
    out << "Jestem wektorem pod adresem: " << this << endl;
    out << "Moj wymiar to: " << _wymiar << endl;
    out << "A elementy:" << endl;
    for (int i = 0; i < _wymiar; i++)
      out << "[" << i << "] = \t" << _liczby[i] << endl;
    out << "|-----------END-------------------------------|" << endl;
  }
};

int main() {
  const double wartosci[] = { 1, 2, 3 };
  VektorNd v1(wartosci, 3);
  v1.wypisz();
  VektorNd v2(v1);
  v2.wypisz();
  v2.setCoef(5, 0);
  v1.wypisz();
  v2.wypisz();

  ofstream file("plik.txt"); // w PDF: "C:\\plik.txt"
  v1.wypisz(file);           // to samo, ale do pliku
  cout << "Zapisano v1 do pliku plik.txt" << endl;
  return 0;
}
