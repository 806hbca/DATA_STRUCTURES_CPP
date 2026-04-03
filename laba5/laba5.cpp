

#include <iostream>
#include <fstream>
using namespace std;

void print(int** arr,int n, int m)
{
    
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cout << arr[i][j] << " ";
        }
        cout << "\n";
    }
}


void sortt(int** a, int* b, int st_j, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            if (a[j][st_j] == b[i])
            {
                int * tmp = a[j];
                a[j] = a[i];
                a[i] = tmp;
            }
        }
    }
}

int** f(int* mas, int n, int m)
{
    int* b = new int[n];
    for (int i = n * m; i < n * m + n; i++)
    {
        b[i- n * m]=mas[i];
    }
    /*for (int j = 0; j < n; j++)
    {
        cout << b[j] << " ";
    }*/
    //cout << "\n";
    int st_j = -1;
    int** a = new int* [n];
    for (int i = 0; i < n; i++)
    {
        a[i] = new int[m];
        for (int j = 0; j < m; j++)
        {
            a[i][j] = mas[i*m+j];
            if (b[0] == a[i][j])
            {
                st_j = j;
            }
        }
    }
    //cout << "\n" << st_j<<"\n";
    //print(a,n,m);
    sortt(a, b, st_j, n);
    //cout << "\n";
    //print(a,n,m);
    return a;
    for (int i = 0; i < n; i++)
    {

        delete a[i];
    }
    delete[] a;
    delete[] b;
    
}

int main()
{
    ifstream fin("inp2.txt");
    int n, m;
    fin >> n >> m;
    int* mas = new int[n * m+n];
    for (int i = 0; i < n * m+n; i++)
    {
        fin >> mas[i];
    }
    int**a = f(mas,n,m);
    print(a, n, m);
    for (int i = 0; i < n; i++)
    {

        delete a[i];
    }
    delete[] a;
}

