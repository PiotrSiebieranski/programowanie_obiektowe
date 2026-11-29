// Laboratorium 2 - zadania na zajecia
// Zadanie 1: klasa bedaca tablica wektorow, z glebokim kopiowaniem - DWIE KONCEPCJE.
// Zadanie 2: operator >> (wczytywanie ze strumienia).
// Zadanie 3: operator przypisania w idiomie kopiuj-zamien.
//
// Format wczytywania:  liczba_wektorow, a potem kazdy wektor jako: wymiar x1 x2 ... xN
//   np.   2
//         3  1 2 3
//         2  4.5 6
//
// ---------------------------------------------------------------------------------
// POROWNANIE KONCEPCJI
//
// Koncepcja 1: VektorNd vektory[N]; int size;   (klasa VectorOfVectors)
//   + prosta, nie ma wlasnej alokacji pamieci w tej klasie
//   + tak naprawde kompilator sam wygenerowalby poprawne kopiowanie: domyslny
//     konstruktor kopiujacy kopiuje tablice element po elemencie, uzywajac
//     glebokiego konstruktora kopiujacego VektorNd (tu napisane recznie, bo
//     wymaga tego zadanie)
//   - stala pojemnosc N (nie da sie dodac wiecej wektorow)
//   - zawsze tworzy N obiektow VektorNd, nawet gdy uzywamy 1 (sizeof jest duzy)
//   - wymaga konstruktora bezparametrowego w VektorNd
//   - swap musi zamienic wszystkie N elementow (koszt O(N))
//
// Koncepcja 2: VektorNd *vektory; int size;     (klasa VectorOfVectors2)
//   + dowolna liczba wektorow, pamiec dokladnie na tyle, ile trzeba
//   + maly obiekt (wskaznik + int), swap to zamiana 2 pol (koszt O(1))
//   - trzeba samemu napisac konstruktor kopiujacy, operator= i destruktor
//     (regula trzech) - domyslne kopiowanie skopiowaloby tylko wskaznik
//     i bylyby te same problemy co w Zadaniu 2 z przygotowania
//   - new VektorNd[n] tez wymaga konstruktora bezparametrowego w VektorNd
// ---------------------------------------------------------------------------------

#ifndef VECTOROFVECTORS_H
#define VECTOROFVECTORS_H

#include <iostream>
#include <utility>
#include "VektorNd.h"

// =================================================================================
// KONCEPCJA 1: tablica o stalym rozmiarze wewnatrz obiektu
// =================================================================================
class VectorOfVectors {
public:
    static const int N = 10; // maksymalna liczba wektorow

private:
    VektorNd vektory[N]; // N obiektow VektorNd tworzonych konstruktorem bezparametrowym
    int size;            // ile z nich jest faktycznie uzywanych

public:
    VectorOfVectors() : size(0) {}

    // Konstruktor kopiujacy: kazdy wektor kopiowany gleboko (operator= z VektorNd)
    VectorOfVectors(const VectorOfVectors& oryginal) : size(oryginal.size) {
        for (int i = 0; i < size; i++)
            vektory[i] = oryginal.vektory[i];
    }

    // Destruktor: nic nie alokujemy w tej klasie. Elementy tablicy vektory
    // zostana zniszczone automatycznie (wywola sie ~VektorNd dla kazdego z nich).
    ~VectorOfVectors() {}

    friend void swap(VectorOfVectors& a, VectorOfVectors& b) noexcept {
        for (int i = 0; i < N; i++)
            swap(a.vektory[i], b.vektory[i]); // swap z VektorNd - bez kopiowania danych
        std::swap(a.size, b.size);
    }

    // Idiom kopiuj-zamien
    VectorOfVectors& operator=(const VectorOfVectors& right) {
        VectorOfVectors tmp(right); // kopiuj
        swap(*this, tmp);           // zamien
        return *this;               // tmp zabiera stare dane i je niszczy
    }

    // Dodaje kopie wektora na koniec. Zwraca false, gdy tablica jest pelna.
    bool dodaj(const VektorNd& v) {
        if (size >= N) return false;
        vektory[size++] = v;
        return true;
    }

    int getSize() const { return size; }
    VektorNd& operator[](int i) { return vektory[i]; }
    const VektorNd& operator[](int i) const { return vektory[i]; }

    friend std::ostream& operator<<(std::ostream& left, const VectorOfVectors& right);
    friend std::istream& operator>>(std::istream& left, VectorOfVectors& right);
};

inline std::ostream& operator<<(std::ostream& left, const VectorOfVectors& right) {
    left << "VectorOfVectors (size = " << right.size << ", max " << VectorOfVectors::N << "):\n";
    for (int i = 0; i < right.size; i++)
        left << "  [" << i << "] " << right.vektory[i] << "\n";
    return left;
}

inline std::istream& operator>>(std::istream& left, VectorOfVectors& right) {
    int n;
    if (!(left >> n))
        return left;
    if (n < 0 || n > VectorOfVectors::N) { // za duzo wektorow dla tej koncepcji
        left.setstate(std::ios::failbit);
        return left;
    }
    VectorOfVectors tmp;
    for (int i = 0; i < n; i++)
        if (!(left >> tmp.vektory[i]))
            return left; // blad - right bez zmian
    tmp.size = n;
    swap(right, tmp);
    return left;
}

// =================================================================================
// KONCEPCJA 2: tablica alokowana dynamicznie
// =================================================================================
class VectorOfVectors2 {
    VektorNd* vektory;
    int size;

public:
    VectorOfVectors2() : vektory(nullptr), size(0) {}

    VectorOfVectors2(const VektorNd tab[], int n) : vektory(nullptr), size(0) {
        if (n > 0) {
            vektory = new VektorNd[n];
            size = n;
            for (int i = 0; i < n; i++)
                vektory[i] = tab[i];
        }
    }

    // Konstruktor kopiujacy: NOWA tablica + gleboka kopia kazdego wektora
    VectorOfVectors2(const VectorOfVectors2& oryginal) : vektory(nullptr), size(0) {
        if (oryginal.size > 0) {
            vektory = new VektorNd[oryginal.size];
            size = oryginal.size;
            for (int i = 0; i < size; i++)
                vektory[i] = oryginal.vektory[i];
        }
    }

    // Destruktor: delete[] wywola ~VektorNd dla kazdego elementu, a potem zwolni tablice
    ~VectorOfVectors2() {
        delete[] vektory;
    }

    friend void swap(VectorOfVectors2& a, VectorOfVectors2& b) noexcept {
        std::swap(a.vektory, b.vektory); // tylko wskazniki - O(1)
        std::swap(a.size, b.size);
    }

    // Idiom kopiuj-zamien
    VectorOfVectors2& operator=(const VectorOfVectors2& right) {
        VectorOfVectors2 tmp(right); // kopiuj
        swap(*this, tmp);            // zamien
        return *this;                // ~tmp zwolni stara tablice *this
    }

    // Dodaje kopie wektora na koniec (tablica rosnie o 1). Tez w stylu kopiuj-zamien:
    // jesli cos sie nie uda, obiekt zostaje w poprzednim stanie.
    void dodaj(const VektorNd& v) {
        VectorOfVectors2 tmp;
        tmp.vektory = new VektorNd[size + 1];
        tmp.size = size + 1;
        for (int i = 0; i < size; i++)
            tmp.vektory[i] = vektory[i];
        tmp.vektory[size] = v;
        swap(*this, tmp);
    }

    int getSize() const { return size; }
    VektorNd& operator[](int i) { return vektory[i]; }
    const VektorNd& operator[](int i) const { return vektory[i]; }

    friend std::ostream& operator<<(std::ostream& left, const VectorOfVectors2& right);
    friend std::istream& operator>>(std::istream& left, VectorOfVectors2& right);
};

inline std::ostream& operator<<(std::ostream& left, const VectorOfVectors2& right) {
    left << "VectorOfVectors2 (size = " << right.size << "):\n";
    for (int i = 0; i < right.size; i++)
        left << "  [" << i << "] " << right.vektory[i] << "\n";
    return left;
}

inline std::istream& operator>>(std::istream& left, VectorOfVectors2& right) {
    int n;
    if (!(left >> n))
        return left;
    if (n < 0) {
        left.setstate(std::ios::failbit);
        return left;
    }
    VectorOfVectors2 tmp;
    if (n > 0) {
        tmp.vektory = new VektorNd[n];
        tmp.size = n;
        for (int i = 0; i < n; i++)
            if (!(left >> tmp.vektory[i]))
                return left; // blad - tmp sprzata, right bez zmian
    }
    swap(right, tmp);
    return left;
}

#endif
