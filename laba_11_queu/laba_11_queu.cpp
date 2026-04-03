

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

struct Queue
{
    int size = 0;
    Node* head = nullptr;
    Node* tail = nullptr;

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
        if (tail != nullptr)
        {
            tail->next_ptr = node;
            size++;
        }
        tail = node;
    }
    void strange_remove(string t)
    {
        for (int i = 0; i < size; i++)
        {
            if (head->dat == t)
            {
                get();
            }
            else
            {
                put(head->dat);
                get();
            }
        }
    }
    void remove(string t)
    {
        int k = 0;
        for (int i = 0; i < size + k; i++)
        {
            if (head->dat == t)
            {
                get();
                k++;
            }
            else
            {
                put(head->dat);
                get();
            }
        }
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
    bool isEmpty()
    {
        return size;
    }
    void print_to_file_and_del(string a)
    {
        print_to_file(a);
        del_all();
        cout << "Список пуст\n";
    }
    void add_k_el(int k, int num)
    {
        if (num >= size)
        {
            cout << "can not\n";
            return;
        }
        for (int i = 0; i < num-1; i++)
        {
            string t = get();
            put(t);
        }
        for (int i = 0; i < k; i++)
        {
            string t;
            cin >> t;
            put(t);
        }
        for (int i = 0; i < size-k-num + 1; i++)
        {
            string t = get();
            put(t);
        }
        
    }
};

int main()
{
    Queue q;
    q.catch_value_from_file("inp.txt");
    q.print();
    q.remove("aaaaaa");
    q.print();
    q.add_k_el(3, 3);
    q.print();
}

