#include <iostream>
#include <cmath>
#include <vector>
#include <string>
using namespace std;

string to_binary(int x, int k)
{
    string wynik = "";

    if(x == 0)
    {
        for(int i = 0; i < k; i++)
        {
            wynik += "0";
        }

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
        {
            wynik += mull;
        }
        
        s.pop_back();
        mull *= 2;
    }

    return wynik;
}


int main()
{
    int k = 8;

    vector<int> v;

    for(int i = 1; i < pow(2,k); i++)
    {
    
        string bin = to_binary(i,k);

        if( (bin[bin.length()-1] == '1') && bin[0] == '1')
        {
            v.push_back(to_int(bin));
        }

    }

    
    for(auto x: v)
    {
        cout << x << '\n';
    }    
    
    return 0;
}