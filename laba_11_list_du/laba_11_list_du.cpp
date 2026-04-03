

#include <iostream>
#include <fstream>

using namespace std;

struct Node
{
    Node* next = nullptr;
    Node* last = nullptr;
    char* str;
    int n;
    void app(char* a, int nn, Node* tail)
    {
        n = nn;
        str = a;
        last = tail;
    }
    
};

void print_ch(char* a, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << a[i];
    }
    cout << ' ';
}
void print_ch_to_file(char* a, int n, ofstream& fout)
{
    for (int i = 0; i < n; i++)
    {
        fout << a[i];
    }
    fout << '\n';
}

bool sim(char* y1, int n1, char* y2, int n2)
{
    if (n1 != n2)
    {
        return 0;
    }
    for (int i = 0; i < n1; i++)
    {
        if (y1[i] != y2[i]) return 0;
    }
    return 1;
}

struct List
{
    Node* head= nullptr;
    Node* tail = nullptr;
    int size = 0;
    void add(char* a, int nn)
    {
        Node* no = new Node;
        no->app(a, nn, tail);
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
            print_ch(node->str, node->n);
            node = node->next;
        }
        cout << '\n';
    }

    void catch_from_file(char* a)
    {
        ifstream fin(a, ios::binary);
        int nn;
        fin >> nn;
        int k = ios::cur+2;
        int cur = 0;
        int count = 0;
        while (!fin.eof() && count!=nn)
        {
            fin.seekg(k, ios::beg);
            char t;
            fin.get(t);
            while (t != '\r')
            {
                fin.get(t);
                cur++;
            }
            char* str1 = new char[cur];
            fin.seekg(k, ios::beg);
            for (int i = 0; i < cur; i++)
            {
                fin >> str1[i];
            }
            add(str1, cur);
            k = k + cur + 2;
            cur = 0;
            count++;
        }
        fin.close();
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
        char* t = new char[cur];
        for (int i = 0; i < cur; i++)
        {
            t[i] = a[i];
        }
        if (head != nullptr)
        {
            while (sim(head->str,head->n, t, cur) && head->next != nullptr)
            {
                Node* nodd = head->next;
                delete head;
                head = nodd;
                size--;
            }
            if (sim(head->str, head->n, t, cur) && head->next == nullptr)
            {
                delete head;
                head = nullptr;
                tail = nullptr;
                size--;
            }
            if (head == nullptr) { delete[] t; return; }
            Node* node = head->next;
            Node* node2 = head;
            while (node != nullptr && node->next != nullptr)
            {
                if (sim(node->str, node->n, t, cur))
                {
                    Node* nod = node->next;
                    node->last->next = node->next;
                    node->next->last = node->last;
                    delete node;
                    node = nod;
                    size--;
                }
                else
                {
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
            char* t = new char[cur];
            for (int i = 0; i < cur; i++)
            {
                t[i] = a[i];
            }
            noded->app(t, cur, node);
            node->next = noded;
            node = noded;
        }
        
        node->next = nodel;
        nodel->last = node;
        
        size += k;
    }
    bool isEmpty()
    {
        return size;
    }
    void pop_back()
    {
        Node* node = tail;
        tail = tail->last;
        tail->next = nullptr;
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
            print_ch_to_file(node->str, node->n, fout);
            node = node->next;
        }
        fout << '\n';
        fout.close();
    }
    void del_all()
    {
        while (size-1)
        {
            pop_back();
        }
    }
    void print_to_file_and_del(char* a)
    {
        print_to_file(a);
        del_all();
        cout << "Список пуст\n";
    }
};
int main()
{
    setlocale(0, "");
    List myt;
    char fff[] = "inp.txt";
    char* ff = (char*)fff;
    myt.catch_from_file(ff);
    myt.print();
    myt.det_del();
    myt.print();
    myt.add_k_el(2, 1);
    //myt.print_to_file("out.txt");
    char hhh[] = "out.txt";
    char* hh = (char*)hhh;
    myt.print_to_file_and_del(hh);
}

