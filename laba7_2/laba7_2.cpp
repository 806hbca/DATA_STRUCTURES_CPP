#include <fstream>
#include <iostream>
#include <cmath>
#include <cstdarg>

using namespace std;

double maxx(double a, double b)
{
    return (a > b) ? a : b;
}

void print(double** arr, int n, int m)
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

double len_line(double x1,double y1, double x2, double y2)
{
    //cout << x2 - x1 << "\t" << y2 - y1 << "\t" << sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2))<<"\n";
    return sqrt(pow(x2 - x1,2) + pow(y2 - y1, 2));
}

double square(double x1, double y1, double x2, double y2, double x3, double y3)
{
    return 0.5 * abs((x2 - x1) * (y3 - y1) - (x3 - x1) * (y2 - y1));
}

//double square1(double k, ...)
//{
//    double max_len_line = 0;
//    double** a = new double* [k*2];
//    double* p = &k;
//    p++;
//    
//    for (int i = 0; i < k; i++)
//    {
//        a[i] = new double[2];
//        for (int j = 0; j < 2; j++)
//        {
//            a[i][j]=*p;
//            p++;
//        }
//    }
//    for (int i = 0; i < k; i++)
//    {
//        for (int j = 0; j < k; j++)
//        {
//            max_len_line = maxx(len_line(a[i][0], a[i][1], a[j][0], a[j][1]), max_len_line);
//        }
//    }
//    //print(a, k, 2);
//    return max_len_line;
//}

double square1(double x1, double y1, double k, ...)
{
    double *p1,*p2;

    va_list args;
    va_start(args, k);
    int t = k;
    double max_len_line = 0;
    double** a = new double* [k * 2];
    for (int i = 0; i < t; i++)
    {
        a[i] = new double[2];
        for (int j = 0; j < 2; j++)
        {
            a[i][j] = va_arg(args, double);
        }
    }
    p1 = a[0];
    p2 = a[0];
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < k; j++)
        {
            double t = len_line(a[i][0], a[i][1], a[j][0], a[j][1]);
            if (t > max_len_line)
            {
                max_len_line = t;
                p1 = a[i];
                p2 = a[j];
            }
        }
    }

    va_end(args);
    return square(p1[0],p1[1],p2[0],p2[1],x1,y1);
}

int main()
{
    ifstream fin1("inp3.txt");
    double x1, y1, x2, y2, x3, y3, x4, y4, x5, y5,x6,y6;
    fin1>> x1>> y1>> x2>> y2>> x3>> y3 >> x4 >> y4 >> x5 >> y5;
    //cout << square(x1, y1, x2, y2, x3, y3)<<"\n";
    cout << "Put new point: ";
    cin >> x6 >> y6;
    cout<< square1(x6, y6, 5, x1, y1, x2, y2, x3, y3, x4, y4, x5, y5);
}

