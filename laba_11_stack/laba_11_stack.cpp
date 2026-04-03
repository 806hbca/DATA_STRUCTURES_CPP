#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Node
{
    string dat;
    Node* next_ptr;
    void adddate(string a)
    {
        dat = a;
        next_ptr = nullptr;
    }
};

struct Stack
{
    int size = 0;
    Node* head = nullptr;

    string get()
    {
        string ans = head->dat;
        Node* node = head;
        head = head->next_ptr;
        delete node;
        size--;
        return ans;
    }
    void put(string a)
    {
        Node* node = new Node;
        node->adddate(a);
        if (head == nullptr)
        {
            head = node;
            size = 1;
        }
        else
        {
            node->next_ptr = head;
            head = node;
            size++;
        }
    }
    void remove(string t)
    {
        Stack ss;
        int k = size;
        for (int i = 0; i < k; i++)
        {
            if (head->dat == t)
            {
                get();
            }
            else
            {
                ss.put(head->dat);
                get();
            }
        }
        for (int i = 0; i < ss.size; i++)
        {
            put(ss.get());
        }

    }
    void catch_value_from_file(string a)
    {
        ifstream fin(a);
        int n;
        fin >> n;
        for (int i = 0; i < n; i++)
        {
            string t;
            fin >> t;
            put(t);
        }
        fin.close();
    }
    void del_all()
    {
        while (size)
        {
            get();
        }
    }
    void print_to_file(string a)
    {
        ofstream fout(a);
        Node* node = head;
        fout << size << '\n';
        while (node != nullptr)
        {
            fout << node->dat << ' ';
            node = node->next_ptr;
        }
        fout << '\n';
        fout.close();
    }
    void print()
    {
        Node* node = head;
        while (node != nullptr)
        {
            cout << node->dat << ' ';
            node = node->next_ptr;
        }
        cout << '\n';
    }
    bool isEmpty()
    {
        return size;
    }
    void add_k_el(int k, int num)
    {
        if (num >= size)
        {
            cout << "can not\n";
            return;
        }
        Stack ss;
        for (int i = 0; i < num - 1; i++)
        {
            ss.put(get());
        }
        for (int i = 0; i < k; i++)
        {
            string t;
            cin >> t;
            put(t);
        }
        while (ss.isEmpty())
        {
            put(ss.get());
        }
    }
};
int main()
{
    Stack s;
    s.catch_value_from_file("inp.txt");
    s.print();
    s.remove("aaaaaa");
    s.print();
    
    s.add_k_el(3, 3);
    s.print();
}

