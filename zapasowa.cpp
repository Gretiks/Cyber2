#include <iostream>
#include <cmath>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

string to_binary(int x, int k)
{
    string wynik;
    if(x == 0) return string(k,'0');
    if(x <= 0) return string("-1");


    int temp_x = x;
    while (temp_x > 0)
    {
        wynik += (temp_x % 2 == 0 ? '0' : '1');
        temp_x /=2;
    }

    
    reverse(wynik.begin(), wynik.end());
    if (wynik.length() < k)
    wynik.insert(0, k-wynik.length(), '0');

    return wynik;
 }
 
 int to_int(string s)
 {
    int wynik = 0;
    int mull = 1;
    
    while(s.length() > 0)
    {
        if(s[s.length()-1] == '1') wynik += mull;
        
        s.pop_back();
        mull *= 2;
    }
    return wynik;
}


int degree(int x) {
    int deg = -1;
    while (x > 0) 
    {
        x >>= 1;
        deg++;
    }
    return deg;
}

int multi(int a, int b, vector<int> poly)
{

    int tab[] = {0,0,0,0,0,0,0,0,0,0,0,0,0};

    string sa, sb;
    sa = to_binary(a,7);
    sb = to_binary(b,7);

    for( int i = 0; i < 7; i++)
    {
        for( int j = 0; j < 7; j++)
        {
            if((sa[i] - '0') && (sb[j] - '0'))
            {
                int stopien = (6 - i) + (6 - j); 
                tab[stopien] ^= 1; 
            }
        }
    }

    string first_part;
    int wynik = 0;

    for(int i = 6; i >= 0; i--)
    {
        if(tab[i])
            first_part.append("1");
        else
            first_part.append("0");
    }

    wynik = to_int(first_part);
    for(int i = 7; i <= 12; i++)
    {
        if(tab[i] == 1)
            wynik ^= poly[i-7];
    }


    return wynik;
}


vector<int> generator(int a, int b, int poly)
{
    vector<int> wynik;
    int curr = poly;
    wynik.push_back(curr);

    for(int i = 8; i <= degree(a) + degree(b); i++)
    {
        if(curr & (1 << 7))
        {
            curr <<= 1;
            curr = to_int(to_binary(curr,9).substr(1,9));
            wynik.push_back(curr);
        }
        else
        {
            curr <<=1;
            wynik.push_back(curr);
        }
    }
    return wynik;
}


int main()
{

    int a, b, poly;
    a = 115;
    b = 125;
    poly = to_int("10111111");
    
    int wynik_obliczen = multi(a, b,generator(a, b, poly));
cout << wynik_obliczen << '\n' << to_binary(wynik_obliczen, 8);

}

