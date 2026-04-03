#include <fstream>
#include <iostream>
#include <string>
#include <set>
//#include "bits/stdc++.h"



using namespace std;

ifstream fin("inp.dat");
ofstream fout("out.dat");

struct student
{
    string FIO, numb, adress;
    int reyt;
};

struct point
{
    student a;
    point* next, *last = nullptr;
};

struct list
{
    point* head = nullptr;
    int n;
    
    int* ttt;
    list()
    {
        fin >> n;
        add_all();
        ttt = new int[n];
    }

    int size()
    {
        return n;
    }

    void add_all()
    {
        int p = 0;
        head = new point;
        getline(fin >> ws, head->a.FIO);
        fin >> head->a.numb;
        getline(fin >> ws, head->a.adress);
        fin >> head->a.reyt;
        p++;
        head->next = nullptr;
        point* nn = head;
        for (int i = p; i < n; i++)
        {
            nn->next = new point;
            nn->next->last = nn;
            nn = nn->next;
            nn->next = nullptr;
            getline(fin>>ws, nn->a.FIO);
            fin >> nn->a.numb;
            getline(fin >> ws, nn->a.adress);
            fin >> nn->a.reyt;
        }
    }
    void print()
    {
        int a = 0;
        cout << head->a.FIO << "\n" << head->a.numb << "\n" << head->a.adress << "\n" << head->a.reyt << "\n\n";
        a++;
        point* nn = head;
        for (int i = a; i < n; i++)
        {
            nn = nn->next;
            cout << nn->a.FIO << "\n" << nn->a.numb << "\n"  << nn->a.adress << "\n" << nn->a.reyt <<"\n\n";
        }
    }

    void del_simmilar()
    {
        point*p2, *p1 = head;
        set<string> sss;
        while (p1 != nullptr)
        {
            p2 = p1->next;
            while (p2 != nullptr)
            {
                point* p2next = p2->next;
                if (p2->a.numb == p1->a.numb)
                {
                    p2->last->next = p2->next;
                    if (p2->next != nullptr)
                        p2->next->last = p2->last;
                    sss.insert(p1->a.numb);
                    n--;
                }
                p2 = p2next;
            }
            p1 = p1->next;
        }
        p1 = head;
        while (p1 != nullptr)
        {
            point* p1next = p1->next;
            if (sss.count(p1->a.numb))
            {
                if (p1->last != nullptr)
                    p1->last->next = p1->next;
                else
                    head = p1->next;
                if (p1->next != nullptr)
                    p1->next->last = p1->last;
                n--;
            }
            p1 = p1next;
        }
    }

    void add_el(string f, student t)
    {
        point* p1 = head;
        bool fl = 1;
        while (p1 != nullptr && fl)
        {
            if (p1->a.FIO.substr(0, p1->a.FIO.find(' ')) == f)
            {
                point* newp = new point;
                newp->a.FIO = t.FIO;
                newp->a.adress = t.adress;
                newp->a.numb = t.numb;
                newp->a.reyt = t.reyt;
                newp->next = p1;
                newp->last = p1->last;
                if (p1->last != nullptr)
                    p1->last->next = newp;
                else
                    head = newp;
                p1->last = newp;
                n++;
                fl = 0;
            }
            p1 = p1->next;
        }
    }
    void safe_to_file()
    {
        fout << n << "\n\n";
        int a = 0;
        fout << head->a.FIO << "\n" << head->a.numb << "\n" << head->a.adress << "\n" << head->a.reyt << "\n\n";
        a++;
        point* nn = head;
        for (int i = a; i < n; i++)
        {
            nn = nn->next;
            fout << nn->a.FIO << "\n" << nn->a.numb << "\n" << nn->a.adress << "\n" << nn->a.reyt << "\n\n";
        }
    }
};



int main()
{
    setlocale(LC_ALL, "russian");
    system("chcp 1251");
    system("cls");
    list stud;
    stud.print();
    stud.del_simmilar();
    cout << "\n\n";
    stud.print();
    cout << "\n\n";
    student t;
    getline(fin >> ws, t.FIO);
    fin >> t.numb;
    getline(fin >> ws, t.adress);
    fin >> t.reyt;
    stud.add_el("Кузнецова", t);
    cout << "\n\n";
    stud.safe_to_file();
}
