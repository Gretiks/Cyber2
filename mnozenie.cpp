#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
using namespace std;

string to_binary(int x, int k)
{
    if (x < 0) x = 0;
    string wynik;
    while (x > 0)
    {
        wynik += (x % 2 == 0 ? '0' : '1');
        x /= 2;
    }
    reverse(wynik.begin(), wynik.end());
    if ((int)wynik.size() < k)
        wynik.insert(0, k - wynik.size(), '0');
    else if ((int)wynik.size() > k)
        wynik = wynik.substr(wynik.size() - k);
    return wynik;
}

int to_int(string s)
{
    int wynik = 0;
    int mul = 1;
    while (s.length() > 0)
    {
        if (s.back() == '1') wynik += mul;
        s.pop_back();
        mul *= 2;
    }
    return wynik;
}

int degree(int x)
{
    int deg = -1;
    while (x > 0)
    {
        x >>= 1;
        deg++;
    }
    return deg;
}

vector<int> generator(int a, int b, int poly)
{
    vector<int> wynik;
    int curr = poly;
    wynik.push_back(curr);

    // naprawiona pętla – nie obcina bitów
    for (int i = 8; i <= degree(a) + degree(b); i++)
    {
        curr <<= 1;
        wynik.push_back(curr);
    }

    return wynik;
}

int multi(int a, int b, vector<int> poly)
{
    int tab[14] = {0};
    string sa = to_binary(a, 7);
    string sb = to_binary(b, 7);

    for (int i = 0; i < 7; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            if ((sa[i] - '0') && (sb[j] - '0'))
            {
                int stopien = (6 - i) + (6 - j);
                tab[stopien] ^= 1;
            }
        }
    }

    // Stwórz produkt 14-bitowy (pełny)
    int product = 0;
    for (int i = 0; i < 14; i++)
        if (tab[i]) product |= (1 << i);

    // Redukcja z użyciem poly[0]
    int base_poly = poly[0];
    for (int i = 13; i >= 7; i--)
    {
        if (product & (1 << i))
        {
            product ^= base_poly << (i - 7);
        }
    }

    int wynik = product & 0x7F; // dolne 7 bitów po redukcji
    return wynik;
}

int main()
{
    int a = 115;
    int b = 125;
    int poly = to_int("10111111");

    vector<int> gen = generator(a, b, poly);
    int wynik_obliczen = multi(a, b, gen);

    cout << wynik_obliczen << '\n'
         << to_binary(wynik_obliczen, 8) << '\n';
}