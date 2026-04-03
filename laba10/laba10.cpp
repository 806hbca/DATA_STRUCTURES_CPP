#include <fstream>
#include <iostream>
#include <string>
#include <ctime>

using namespace std;










void print(string* mas_str,int n)
{
    for (int i = 0; i < n; i++)
    {
        
        cout << mas_str[i] << " ";
    }
    cout << endl;
}

string* ins(string* mas_str, int& n, string p,int m)
{
    m--;
    int t=0;
    n++;
    string* mas_str1 = new string[n+1];
    for (int i = 0; i < n; i++)
    {
        if (i == m)
        {
            mas_str1[i] = p;
            t = 1;
            continue;
        }
        mas_str1[i] = mas_str[i - t];
    }
    delete[] mas_str;
    return mas_str1;
}

int main()
{
    ifstream fin("inp.txt");
    
    int n;
    fin >> n;
    string* mas_str = new string [n];
    
    for (int i = 0; i < n; i++)
    {
        string t;
        fin >> t;
        mas_str[i]= t;
    }
    print(mas_str, n);
    int m;
    string p;
    fin >> m >> p;
    if (m > n+1 || m < 1)
    {
        return 1;
    }
    
    mas_str = ins(mas_str, n, p, m);
    print(mas_str, n);
    delete[] mas_str;
}

