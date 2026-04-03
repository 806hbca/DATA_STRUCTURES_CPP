#include <iostream>
#include <fstream>
using namespace std;


void print(int** arr, int n, int m)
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

int** del(int** mas, int n)
{
    int** a = new int* [n/2];
    for (int i = 0; i < n/2; i++)
    {
        a[i] = mas[i*2+1];
    }
    return a;
    for (int i = 0; i < n; i++)
    {

        delete mas[i];
    }
    delete[] mas;
}

int* del(int* mas, int& n)
{
    int count_zero=0, first_zero=-1, last_zero=-1;
    for (int i = 0; i < n; i++)
    {
        if ( mas[i]==0)
        {
            if (first_zero == -1) 
            {
                first_zero = i;
            }
            last_zero = i;
            count_zero += 1;
        }
    }
    if (count_zero < 2)
    {
        return mas;
    }
    else
    {
        int t = first_zero + count_zero + n - last_zero-1;
        int* a1 = new int[t];
        for (int i = 0; i < first_zero; i++)
        {
            a1[i] = mas[i];
        }
        for (int i = first_zero; i < first_zero + count_zero; i++)
        {
            a1[i] = 0;
        }
        last_zero++;
        for (int i = first_zero + count_zero; i < t; i++)
        {
            a1[i] = mas[last_zero];
            last_zero++;
        }
        n = t;
        return a1;
        delete[] a1;
    }
    
    
}

int main()
{
    //1
    ifstream fin("mas2.txt");
    int n, m;
    fin >> n >> m;
    int** a = new int* [n];
    for (int i = 0; i < n; i++)
    {
        a[i] = new int[m];
        for (int j = 0; j < m; j++)
        {
            fin>>a[i][j];
            
        }
    }
    print(a, n, m);
    a = del(a,n);
    cout << endl;
    print(a, n/2, m);
    for (int i = 0; i < n/2; i++)
    {
        delete a[i];
    }
    delete[] a;
    //2
    //ifstream fin("mas1.txt");

    n=10;
    int* a1 = new int[n];
    for (int i = 0; i < n; i++)
    {
        a1[i] = rand()%100;
    }

    a1[0] = 0;
    a1[9] = 0;
    for (int i = 0; i < n; i++)
    {
        cout<<a1[i]<<" ";
    }
    a1 = del(a1, n);
    cout << endl;
    for (int i = 0; i < n; i++)
    {
        cout << a1[i] << " ";
    }
    delete[] a1;
    //a = del(a, n);    
}

