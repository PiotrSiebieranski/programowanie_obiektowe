// Laboratorium 2 - zadania na zajecia
// Klasa VektorNd: wektor N-wymiarowy z dynamiczna alokacja pamieci.
//  - konstruktor bezparametrowy tworzacy "zerowy obiekt" (wymagany przez Zadanie 1)
//  - kopia gleboka (konstruktor kopiujacy)
//  - operator przypisania w idiomie kopiuj-zamien (Zadanie 3)
//  - operator << (wypisanie) i operator >> (wczytanie, Zadanie 2)
//
// Format wczytywania wektora:  wymiar  x1 x2 ... xN     np.  3  1 2 3

#ifndef VEKTORND_H
#define VEKTORND_H

#include <iostream>
#include <utility> // std::swap

class VektorNd {
    double* _liczby; // wskaznik na tablice wspolrzednych
    int _wymiar;     // wymiar wektora

public:
    // Konstruktor bezparametrowy - "zerowy obiekt": poprawny, ale pusty (wymiar 0).
    // Potrzebny, bo bez niego nie da sie utworzyc tablicy VektorNd tab[N]
    // ani new VektorNd[n] (kompilator nie doda go sam, skoro mamy inne konstruktory).
    VektorNd() : _liczby(nullptr), _wymiar(0) {}

    VektorNd(const double liczby[], int wymiar) : _liczby(nullptr), _wymiar(0) {
        if (wymiar > 0) {
            _liczby = new double[wymiar];
            _wymiar = wymiar;
            for (int i = 0; i < _wymiar; i++)
                _liczby[i] = liczby[i];
        }
    }

    // Konstruktor kopiujacy - kopia GLEBOKA (nowa tablica, przepisane wartosci)
    VektorNd(const VektorNd& oryginal) : _liczby(nullptr), _wymiar(0) {
        if (oryginal._wymiar > 0) {
            _liczby = new double[oryginal._wymiar];
            _wymiar = oryginal._wymiar;
            for (int i = 0; i < _wymiar; i++)
                _liczby[i] = oryginal._liczby[i];
        }
    }

    ~VektorNd() {
        delete[] _liczby; // delete[] na nullptr jest bezpieczne
    }

    // Zamiana skladowych dwoch obiektow - tylko wskazniki i liczby, bez kopiowania danych
    friend void swap(VektorNd& a, VektorNd& b) noexcept {
        std::swap(a._liczby, b._liczby);
        std::swap(a._wymiar, b._wymiar);
    }

    // Operator przypisania - idiom kopiuj-zamien (copy-swap)
    VektorNd& operator=(const VektorNd& right) {
        VektorNd tmp(right); // krok KOPIUJ: konstruktor kopiujacy alokuje nowa pamiec.
                             // Jesli new rzuci wyjatek, *this zostaje nietkniety.
        swap(*this, tmp);    // krok ZAMIEN: *this dostaje nowe dane, tmp - stare.
        return *this;        // destruktor tmp zwolni STARA pamiec *this.
    }                        // Samoprzypisanie (a = a) tez dziala poprawnie.

    int getDim() const { return _wymiar; }
    double getCoef(int index) const { return _liczby[index]; }
    void setCoef(double wartosc, int index) { _liczby[index] = wartosc; }
    void getCoefs(double liczby[]) const {
        for (int i = 0; i < _wymiar; i++)
            liczby[i] = _liczby[i];
    }

private:
    void wypisz(std::ostream& out) const {
        out << "(";
        for (int i = 0; i < _wymiar; i++) {
            if (i > 0) out << ", ";
            out << _liczby[i];
        }
        out << ")";
    }

    friend std::ostream& operator<<(std::ostream& left, const VektorNd& right);
    friend std::istream& operator>>(std::istream& left, VektorNd& right);
};

inline std::ostream& operator<<(std::ostream& left, const VektorNd& right) {
    right.wypisz(left);
    return left;
}

// Wczytanie: najpierw wymiar, potem wspolrzedne.
// Jesli dane sa bledne, strumien dostaje stan bledu, a wektor zostaje bez zmian.
inline std::istream& operator>>(std::istream& left, VektorNd& right) {
    int wymiar;
    if (!(left >> wymiar))
        return left;
    if (wymiar < 0) {
        left.setstate(std::ios::failbit);
        return left;
    }
    VektorNd tmp;
    if (wymiar > 0) {
        tmp._liczby = new double[wymiar];
        tmp._wymiar = wymiar;
        for (int i = 0; i < wymiar; i++)
            if (!(left >> tmp._liczby[i]))
                return left; // blad - tmp sam zwolni pamiec, right bez zmian
    }
    swap(right, tmp); // sukces - podmieniamy zawartosc
    return left;
}

#endif
