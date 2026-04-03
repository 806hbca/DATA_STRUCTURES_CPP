#include <iostream>
#include <fstream>
#include <string>
using namespace std;

bool prov(int t, string* arr, string& str)
{
    for (int i = 0; i < t; i++)
    {
        if (arr[i] == str)
        {
            return 1;
        }
    }
    arr[t] = str;
    return 0;
}

int find_numb(string& str)
{
    int ans = 0;
    for (int i = 0; i < str.size(); i++)
    {
        if ('0' <= str[i] && str[i] <= '9')
        {
            ans++;
        }
    }
    return ans;
}

int find_pr(string& str)
{
    int ans = 0;
    for (int i = 0; i < str.size(); i++)
    {
        if (' ' == str[i])
        {
            ans++;
        }
    }
    return ans;
}

int main()
{
    ifstream fin("F1.txt");
    ofstream fout("F2.txt");
    int mx = -1;
    int numb_mx = -1;
    int countt = 0;
    while (!fin.eof())
    {
        string str;
        getline(fin, str);
        str += " ";
        int n = find_pr(str);
        int t = 0;
        string* arr = new string[n];
        int i = 0;
        bool fl = 0;
        while (i<str.size())
        {
            string str1 = "";
            int j = i;
            for (; str[j] != ' '; j++)
            {
                str1 += str[j];
            }
            if (str1 != "")
            {
                countt++;
            }
            int y = find_numb(str1);
            if (y > mx)
            {
                mx = y;
                numb_mx = countt;
            }
            i = j+1;
            fl = prov(t, arr, str1)||fl;
            t++;
        }
        if (fl)
        {
            fout << str << '\n';
        }
    }
    cout << numb_mx;
    fin.close();
    fout.close();
}
