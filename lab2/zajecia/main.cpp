// Laboratorium 2 - zadania na zajecia (Zadanie 1, 2, 3)
//
// Kompilacja:  g++ -std=c++11 -Wall main.cpp -o lab2
// Uruchomienie: ./lab2   (Windows: lab2.exe)
// Plik wektory.txt musi lezec w katalogu, z ktorego uruchamiasz program.

#include <iostream>
#include <fstream>
#include "VektorNd.h"
#include "VectorOfVectors.h"
using namespace std;

void linia(const char* tytul) {
    cout << "\n========== " << tytul << " ==========\n";
}

int main() {
    const double a[] = {1, 2, 3};
    const double b[] = {4, 5};
    const double c[] = {7, 8, 9, 10};
    VektorNd va(a, 3), vb(b, 2), vc(c, 4);

    // ---------------------------------------------------------------- Zadanie 1
    linia("Zadanie 1 - koncepcja 1: VektorNd vektory[N]");
    VectorOfVectors t1;
    t1.dodaj(va);
    t1.dodaj(vb);
    cout << "t1:\n" << t1;

    VectorOfVectors t1Kopia(t1);   // konstruktor kopiujacy
    t1Kopia[0].setCoef(100, 0);    // zmieniamy tylko kopie
    t1Kopia.dodaj(vc);
    cout << "po zmianie kopii - oryginal t1 bez zmian:\n" << t1;
    cout << "t1Kopia:\n" << t1Kopia;

    VectorOfVectors t1Przyp;
    t1Przyp = t1Kopia;             // operator przypisania (kopiuj-zamien)
    t1Przyp[1].setCoef(-1, 1);
    cout << "t1Przyp (po przypisaniu i zmianie) - t1Kopia bez zmian:\n" << t1Przyp << t1Kopia;
    cout << "sizeof(VectorOfVectors) = " << sizeof(VectorOfVectors)
         << " B  (zawsze N = " << VectorOfVectors::N << " wektorow w srodku)\n";

    linia("Zadanie 1 - koncepcja 2: VektorNd *vektory");
    VektorNd tab[] = {va, vb};
    VectorOfVectors2 t2(tab, 2);
    cout << "t2:\n" << t2;

    VectorOfVectors2 t2Kopia(t2);  // konstruktor kopiujacy
    t2Kopia[0].setCoef(100, 0);
    t2Kopia.dodaj(vc);
    cout << "po zmianie kopii - oryginal t2 bez zmian:\n" << t2;
    cout << "t2Kopia:\n" << t2Kopia;

    VectorOfVectors2 t2Przyp;
    t2Przyp = t2Kopia;             // operator przypisania (kopiuj-zamien)
    t2Przyp[1].setCoef(-1, 1);
    cout << "t2Przyp (po przypisaniu i zmianie) - t2Kopia bez zmian:\n" << t2Przyp << t2Kopia;
    cout << "sizeof(VectorOfVectors2) = " << sizeof(VectorOfVectors2)
         << " B  (tylko wskaznik + int)\n";

    // ---------------------------------------------------------------- Zadanie 3
    linia("Zadanie 3 - kopiuj-zamien: a = b = c oraz a = a");
    VectorOfVectors2 x, y;
    x = y = t2;                    // lancuch przypisan dziala, bo operator= zwraca *this
    x = x;                         // samoprzypisanie - bezpieczne dzieki kopiuj-zamien
    cout << "x:\n" << x << "y:\n" << y;
    VektorNd vv(c, 4);
    vv = va;                       // przypisanie wektorow o roznych wymiarach
    vv = vv;
    cout << "vv = " << vv << "\n";

    // ---------------------------------------------------------------- Zadanie 2
    linia("Zadanie 2 - wczytanie ze strumienia plikowego (wektory.txt)");
    ifstream plik("wektory.txt");
    if (!plik) {
        cout << "Nie moge otworzyc pliku wektory.txt\n";
    } else {
        VectorOfVectors2 zPliku;
        if (plik >> zPliku)
            cout << zPliku;
        else
            cout << "Bledny format pliku\n";
    }

    ifstream plik2("wektory.txt");
    VectorOfVectors zPliku1;       // koncepcja 1 tez ma operator >>
    if (plik2 >> zPliku1)
        cout << zPliku1;

    linia("Zadanie 2 - wczytanie ze standardowego wejscia (cin)");
    cout << "Podaj liczbe wektorow, a potem kazdy wektor jako: wymiar x1 x2 ... xN\n";
    cout << "np.  2   3 1 2 3   2 4 5\n> ";

    /////////////////////////
    VectorOfVectors2 vof;
    cin >> vof;
    cout << vof;
    /////////////////////////

    if (!cin)
        cout << "Bledne dane wejsciowe - obiekt pozostal bez zmian.\n";
    return 0;
}
