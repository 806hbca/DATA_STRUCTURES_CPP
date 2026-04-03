// ConsoleApplication2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <fstream>
#include <iostream>

using namespace std;


struct student
{
    char FIO[50], name[50], otch[50], numb[20];
};

int main()
{
    setlocale(LC_ALL, "russian");
    system("chcp 1251");
    system("cls");
    ifstream fin("inp.txt");
    ofstream fout1("students.dat",ios::binary);
    int n;
    fin >> n;
    fout1.write((char*)&n, sizeof(n));
    while (n)
    {
        student a;
        fin >> a.FIO >> a.name >>a.otch>>a.numb;
        fout1.write((char*)&a, sizeof(a));
        n--;
    }
    fout1.close();
    ifstream fin1("students.dat", ios::binary|ios::in);
    fin1.read((char*)&n, sizeof(n));
    while (n)
    {
        student a;
        fin1.read((char*)&a, sizeof(a));
        cout<< a.FIO <<"\t" << a.name <<'\t' << a.otch << '\t' << a.numb << '\n';
        cout << endl;
        n--;
    }
    fin1.close();
}

