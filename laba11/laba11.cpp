

#include <iostream>
#include <string>
using namespace std;

struct point
{
    string key;
    point* next;
    point* last;
    point* end;
};

point* make_point(int n)
{
    point* first,*tmp, * p;
    tmp = new(point);
    first = tmp;
    tmp->last = NULL;
    for (int i = 0; i < n; i++)
    {
        cin >> tmp->key;
        p = new(point);
        tmp->next = p;
        p->last = tmp;
        tmp = p;
    }
    tmp->next = NULL;
    first->end = tmp;
    return first;
}

void push_back(point* po, string k)
{
    point*ll,*p=new(point);
    ll = po->end;
    ll->next = p;
    p->last = ll;
    p->next = NULL;
    p->key = k;
    po->end = p;
}

void add(point* po,int k, int n)
{
    point* tmp=po;
    for (int i = 2; i <= n; i++)
    {
        tmp = tmp->next;
    }
    point*p ,*ll, *first;

    ll = new(point);
    first = ll;
    cin>>ll->key;
    for (int i = 0; i < k-1; i++)
    {
        p = new(point);
        ll->next = p;
        p->last = ll;
        cin >> p->key;
        ll = p;
    }
    ll->next = tmp;
    first->last = tmp->last;
    p=tmp->last;
    p->next = first;
    tmp->last = ll;
}
point* print_point(point* first)
{
    cout << endl;
    if (first == NULL)return NULL;
    point* p = first;
    while (p != NULL)
    {
        cout << p->key << " ";
        p = p->next;
    }
    return first;
}

void del_key(point* first, string el)
{
    point* p = first;
    while (p != NULL && p->key != el)
    {
        p = p->next;
    }
    if (p == NULL)
    {
        cout << "Нет элемента с заданым ключом \n";
    }
    else
    {
        if (p->last != NULL)
            p->last->next = p->next;
        if (p->next != NULL)
            p->next->last = p->last;
        delete p;
    }
}



int main()
{
    point* t=make_point(4);
    print_point(t);
    add(t, 2, 2);
    print_point(t);
    del_key(t, "3");
    print_point(t);
    push_back(t, "9");
    print_point(t);
    push_back(t, "-1");
    print_point(t);
}

