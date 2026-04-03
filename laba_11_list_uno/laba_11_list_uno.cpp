
#include <iostream>
#include <fstream>

using namespace std;

struct Node
{
    Node* next = nullptr;
    char* str;
    void app(char* a)
    {
        str = a;
    }
};
void print_ch(char* a)
{
    for (int i = 0; a[i] != '\0'; i++)
    {
        cout << a[i];
    }
    cout << ' ';
}

void print_ch_to_file(char* a, ofstream& fout)
{
    for (int i = 0; a[i] != '\0'; i++)
    {
        fout << a[i];
    }
    fout << '\n';
}
bool sim(char* y1, char* y2)
{
    int i = 0;
    for (; y1[i] != '\0'&& y2[i] != '\0'; i++)
    {
        if (y1[i] != y2[i]) return 0;
    }
    if (y1[i] == y2[i])
    {
        return 1;
    }
    return 0;
}
struct List
{
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;
    void add(char* a)
    {
        Node* no = new Node;
        no->app(a);
        if (head == nullptr) head = no;
        if (tail != nullptr) tail->next = no;
        tail = no;
        size++;
    }
    void print()
    {
        Node* node = head;
        while (node != nullptr)
        {
            print_ch(node->str);
            node = node->next;
        }
        cout << '\n';
    }
    void catch_from_file(char* a)
    {
        ifstream fin(a, ios::binary);
        int nn;
        fin >> nn;
        int k = ios::cur + 2;
        int cur = 0;
        int count = 0;
        while (!fin.eof() && count != nn)
        {
            fin.seekg(k, ios::beg);
            char t;
            fin.get(t);
            while (t != '\r')
            {
                fin.get(t);
                cur++;
            }
            char* str1 = new char[cur+1];
            fin.seekg(k, ios::beg);
            for (int i = 0; i < cur; i++)
            {
                fin >> str1[i];
            }
            str1[cur] = '\0';
            add(str1);
            k = k + cur + 2;
            cur = 0;
            count++;
        }
        fin.close();
    }
    bool isEmpty()
    {
        return size;
    }
    void pop_front()
    {
        Node* node = head;
        head = head->next;
        size--;
        delete node;
    }
    void print_to_file(char* a)
    {
        ofstream fout(a);
        Node* node = head;
        fout << size << '\n';
        while (node != nullptr)
        {
            print_ch_to_file(node->str, fout);
            node = node->next;
        }
        fout << '\n';
        fout.close();
    }
    void del_all()
    {
        while (size - 1)
        {
            pop_front();
        }
    }
    void print_to_file_and_del(char* a)
    {
        print_to_file(a);
        del_all();
        cout << "Список пуст\n";
    }


    void det_del()
    {
        char a[128];
        cin >> a;
        int cur = 0;
        while (a[cur] != '\0')
        {
            cur++;
        }
        char* t = new char[cur+1];
        for (int i = 0; i < cur; i++)
        {
            t[i] = a[i];
        }
        t[cur] = '\0';
        if (head != nullptr)
        {
            while (sim(head->str, t) && head->next != nullptr)
            {
                Node* nodd = head->next;
                delete head;
                head = nodd;
                size--;
            }
            if (sim(head->str, t) && head->next == nullptr)
            {
                delete head;
                head = nullptr;
                tail = nullptr;
                size--;
            }
            if (head == nullptr) { delete[] t; return; }
            Node* node = head->next;
            Node* last_node = head;
            while (node != nullptr && node->next != nullptr)
            {
                if (sim(node->str, t))
                {
                    last_node->next = node->next;
                    delete node;
                    node = last_node->next;
                    size--;
                }
                else
                {
                    last_node = node;
                    node = node->next;
                }
            }
        }
        delete[] t;
    }
    void add_k_el(int k, int num)
    {
        if (size <= num)
        {
            cout << "can not\n";
            return;
        }
        Node* node = head;
        for (int i = 0; i < num - 1; i++)
        {
            node = node->next;
        }
        Node* nodel = node->next;
        for (int i = 0; i < k; i++)
        {
            Node* noded = new Node;
            char a[128];
            cin >> a;
            int cur = 0;
            while (a[cur] != '\0')
            {
                cur++;
            }
            char* t = new char[cur+1];
            for (int i = 0; i < cur; i++)
            {
                t[i] = a[i];
            }
            t[cur] = '\0';
            noded->app(t);
            node->next = noded;
            node = noded;
        }

        node->next = nodel;
        size += k;
    }
};

int main()
{
    cout << "Hello World!\n";
    char fff[]="inp.txt";
    char* ff = (char*)fff;
    List a;
    a.catch_from_file(ff);
    a.print();
    a.det_del();
    a.print();
    a.add_k_el(2,4);
    a.print();
    
}

