
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

long int step(float exp, int step)
{
    float ans = 1;
    for (int i = 1; i <= step; i++)
    {
        ans *= exp;
    }
    return (long int)ans;
}

void print_pr(int n)
{
    while (n)
    {
        cout << " ";
        n--;
    }
}

int f(string& str, int n,int count_pr, int last_ind)
{
    float exp = 2.7;
    int tmp_count = step(exp, n) - step(exp, n - 1);
    if (last_ind + tmp_count >= str.size())
    {
        for (int i = str.size()-1; i >= last_ind; i--)
        {
            print_pr(count_pr);
            cout << str[i]<<endl;
        }
        return 1;
    }
    f(str,n+1, count_pr+1, tmp_count+ last_ind);
    
    for (int i = tmp_count + last_ind-1; i >= last_ind; i--)
    {
        print_pr(count_pr);
        cout << str[i]<<endl;
    }

}

int main()
{
    setlocale(LC_ALL, "russian");
    ifstream fin("inp.txt");
    string str;
    getline(fin, str);
    int left_part = str.size()/4;
    //cout << str.size() << " " << left_part;
    f(str, 1, left_part + 1, left_part);
    for (int i = 0; i < left_part; i++)
    {
        cout << str[i];
    }
}
