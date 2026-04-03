
#include <iostream>
#include <list>
#include <fstream>
#include <string>
using namespace std;

struct Data
{
    string FIO, data, pasport;
    Data()
    {
        FIO = "-1";
        data = "-1";
        pasport = "-1";
    }
    void Get_from_file(ifstream& a)
    {
        getline(a >> ws, FIO);
        getline(a, data);
        getline(a, pasport);
    }
    void print()
    {
        cout << FIO << "  " << data << "  " << pasport << '\n';
    }
};

int Hesh_func(string str, int n, double A = 0.444)
{
    float k = 0;
    for (auto i : str)
    {
        k += (int)i;
    }
    k = A * k - (int)A * k;
    while ((int)k != k && k - (int)k > 0.0000000001)
    {
        k *= 10;
    }
    return (int)k % n;
}

struct Hash_tab
{
    int cop = 200;
    int n = 0;
    list<Data>* mas = new list<Data>[cop];

    void print()
    {
        for (int i = 0; i < cop; i++)
        {
            if (!mas[i].empty())
            {
                cout << i + 1 << "\n";
                for (auto i : mas[i])
                {
                    i.print();
                }
            }
        }
    }

    void push(Data& a)
    {
        int ind = Hesh_func(a.data, cop);
        mas[ind].push_back(a);
        n++;
    }
};

int main()
{
    setlocale(0, "");
    ifstream fin("inp.txt");
    Hash_tab tab;
    int n;
    fin >> n;
    Data* mas = new Data[n];
    for (int i = 0; i < n; i++)
    {
        mas[i].Get_from_file(fin);
        tab.push(mas[i]);
    }
    tab.print();
}
