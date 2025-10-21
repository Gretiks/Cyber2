#include <iostream>
#include <string>
#include <cmath>
#include <vector>
using namespace std;

string to_binary(int x, int k)
{
    string wynik = "";

    if(x == 0)
    {
        for(int i = 0; i < k; i++)
            wynik += "0";

        return wynik;
    }

    while(x > 0)
    {
        wynik = to_string(x % 2) + wynik;
        x /= 2;
    }
    
    if(wynik.length() < k)
    {
        string front = "";
        for(int i = 0; i < k - wynik.length(); i++)
            front += "0";

        wynik = front + wynik;
    }

    return wynik;
}

int to_int(string s)
{
    int wynik = 0;
    int mull = 1;

    while(s.length() > 0)
    {
        if(s[s.length()-1] == '1')
            wynik += mull;
        
        s.pop_back();
        mull *= 2;
    }

    return wynik;
}

bool divisible(unsigned long long x, vector<int> v) 
{
    for (auto y : v) {
        if (y == 0) continue;
        unsigned long long tmp = x;
        auto degree = [](unsigned long long n) -> int {
            return 63 - __builtin_clzll(n);
        };
        int degX = degree(tmp);
        int degY = degree(y);
        while (degX >= degY) {
            tmp ^= (y << (degX - degY));
            if (tmp == 0) break;
            degX = degree(tmp);
        }
        if (tmp == 0 && y != x) return false;
    }
    return true;
}

int main()
{
    vector <int> git_poly;
    git_poly.push_back(2);
    git_poly.push_back(3);

    vector <int> v;
    vector <int> wynik;
    int counter = 0;

    for(int i = 2; i < 10; i++)
    {
        v.clear();

        for(int j = 1; j < pow(2,i); j++)
        {
        
            string bin = to_binary(j,i);

            for(auto x: bin)
                if(x == '1')
                    counter++;

            if( (counter % 2 == 1) && (bin[bin.length()-1] == '1') && bin[0] == '1')
            {
                v.push_back(to_int(bin));
                counter = 0;
            }

        }

        for(auto x: v)
        {
            if(divisible(x, v) && divisible(x,git_poly) && i != 9)
                git_poly.push_back(x);
            else if(divisible(x, v) && divisible(x,git_poly) && i == 9)
                wynik.push_back(x);
        }
        
    }

    for(auto x: wynik)
        cout << x << '\n';

    return 0;
}