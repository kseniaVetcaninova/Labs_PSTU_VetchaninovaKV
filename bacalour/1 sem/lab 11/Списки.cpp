#include <iostream>
#include <windows.h>
using namespace std;

struct SNode 
{
    int data;
    SNode* next;
};
void printSList(SNode* head) 
{
    if (!head) 
    {
        cout << "Список пуст." << endl;
        return;
    }
    SNode* curr = head;
    while (curr) 
    {
        cout << curr->data << " -> ";
        curr = curr->next;
    }
    cout << "NULL" << endl;
}

void pushFrontS(SNode*& head, int val) 
{
    SNode* newNode = new SNode{ val, head };
    head = newNode;
}

void pushBackS(SNode*& head, int val) 
{
    SNode* newNode = new SNode{ val, nullptr };
    if (!head) 
    {
        head = newNode;
        return;
    }
    SNode* curr = head;
    while (curr->next) curr = curr->next;
    curr->next = newNode;
}

void insertAtS(SNode*& head, int index, int val) 
{
    if (index <= 0 || !head) 
    {
        pushFrontS(head, val);
        return;
    }
    SNode* curr = head;
    for (int i = 0; i < index - 1 && curr->next; i++) 
    {
        curr = curr->next;
    }
    SNode* newNode = new SNode{ val, curr->next };
    curr->next = newNode;
}

void insertBeforeValS(SNode*& head, int target, int val) 
{
    if (!head) return;
    if (head->data == target) 
    {
        pushFrontS(head, val);
        return;
    }
    SNode* curr = head;
    while (curr->next && curr->next->data != target) 
    {
        curr = curr->next;
    }
    if (curr->next) 
    {
        SNode* newNode = new SNode{ val, curr->next };
        curr->next = newNode;
    }
}

void insertAfterValS(SNode* head, int target, int val) 
{
    SNode* curr = head;
    while (curr && curr->data != target) 
    {
        curr = curr->next;
    }
    if (curr) 
    {
        SNode* newNode = new SNode{ val, curr->next };
        curr->next = newNode;
    }
}

void deleteKS(SNode*& head, int index, int k) 
{
    if (!head || k <= 0) return;
    if (index <= 0) 
    {
        for (int i = 0; i < k && head; i++) 
        {
            SNode* temp = head;
            head = head->next;
            delete temp;
        }
        return;
    }
    SNode* curr = head;
    for (int i = 0; i < index - 1 && curr; i++) 
    {
        curr = curr->next;
    }
    if (!curr || !curr->next) return;

    for (int i = 0; i < k && curr->next; i++) 
    {
        SNode* temp = curr->next;
        curr->next = temp->next;
        delete temp;
    }
}

void insertKS(SNode*& head, int index, int k, int baseVal) 
{
    for (int i = 0; i < k; i++) 
    {
        insertAtS(head, index + i, baseVal + i);
    }
}

void insertionSortS(SNode*& head) 
{
    SNode* sorted = nullptr;
    SNode* curr = head;
    while (curr) {
        SNode* next = curr->next;
        if (!sorted || sorted->data >= curr->data) 
        {
            curr->next = sorted;
            sorted = curr;
        } 
        else {
            SNode* temp = sorted;
            while (temp->next && temp->next->data < curr->data) {
                temp = temp->next;
            }
            curr->next = temp->next;
            temp->next = curr;
        }
        curr = next;
    }
    head = sorted;
}
void clearSList(SNode*& head) 
{
    while (head) {
        SNode* temp = head;
        head = head->next;
        delete temp;
    }
}


struct DNode 
{
    int data;
    DNode* prev;
    DNode* next;
};

void printDList(DNode* head) 
{
    if (!head) 
    {
        cout << "Список пуст." << endl;
        return;
    }
    cout << "NULL <-> ";
    DNode* curr = head;
    while (curr) 
    {
        cout << curr->data << " <-> ";
        curr = curr->next;
    }
    cout << "NULL" << endl;
}

void pushFrontD(DNode*& head, int val) 
{
    DNode* newNode = new DNode{ val, nullptr, head };
    if (head) head->prev = newNode;
    head = newNode;
}

void pushBackD(DNode*& head, int val) 
{
    if (!head) {
        pushFrontD(head, val);
        return;
    }
    DNode* curr = head;
    while (curr->next) curr = curr->next;
    DNode* newNode = new DNode{ val, curr, nullptr };
    curr->next = newNode;
}

void insertAtD(DNode*& head, int index, int val) 
{
    if (index <= 0 || !head) {
        pushFrontD(head, val);
        return;
    }
    DNode* curr = head;
    for (int i = 0; i < index - 1 && curr->next; i++) {
        curr = curr->next;
    }
    DNode* newNode = new DNode{ val, curr, curr->next };
    if (curr->next) curr->next->prev = newNode;
    curr->next = newNode;
}

void insertBeforeValD(DNode*& head, int target, int val) 
{
    DNode* curr = head;
    while (curr && curr->data != target) curr = curr->next;
    if (!curr) return;
    if (curr == head) 
    {
        pushFrontD(head, val);
        return;
    }
    DNode* newNode = new DNode{ val, curr->prev, curr };
    curr->prev->next = newNode;
    curr->prev = newNode;
}

void insertAfterValD(DNode* head, int target, int val) 
{
    DNode* curr = head;
    while (curr && curr->data != target) curr = curr->next;
    if (!curr) return;
    DNode* newNode = new DNode{ val, curr, curr->next };
    if (curr->next) curr->next->prev = newNode;
    curr->next = newNode;
}

void deleteKD(DNode*& head, int index, int k) 
{
    if (!head || k <= 0) return;
    DNode* curr = head;
    for (int i = 0; i < index && curr; i++) {
        curr = curr->next;
    }
    for (int i = 0; i < k && curr; i++) 
    {
        DNode* toDelete = curr;
        curr = curr->next;
        if (toDelete->prev) toDelete->prev->next = toDelete->next;
        else head = toDelete->next;
        if (toDelete->next) toDelete->next->prev = toDelete->prev;
        delete toDelete;
    }
}

void insertKD(DNode*& head, int index, int k, int baseVal) 
{
    for (int i = 0; i < k; i++) {
        insertAtD(head, index + i, baseVal + i);
    }
}

void insertionSortD(DNode*& head) 
{
    if (!head || !head->next) return;
    DNode* sorted = nullptr;
    DNode* curr = head;
    while (curr) 
    {
        DNode* next = curr->next;
        curr->prev = curr->next = nullptr;
        if (!sorted || sorted->data >= curr->data) 
        {
            curr->next = sorted;
            if (sorted) sorted->prev = curr;
            sorted = curr;
        }
        else 
        {
            DNode* temp = sorted;
            while (temp->next && temp->next->data < curr->data) {
                temp = temp->next;
            }
            curr->next = temp->next;
            if (temp->next) temp->next->prev = curr;
            temp->next = curr;
            curr->prev = temp;
        }
        curr = next;
    }
    head = sorted;
}

void clearDList(DNode*& head) 
{
    while (head) 
    {
        DNode* temp = head;
        head = head->next;
        delete temp;
    }
}


int main() 
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    cout << " 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК " << endl;
    SNode* sList = nullptr;
    pushBackS(sList, 30);
    pushBackS(sList, 10);
    pushBackS(sList, 40);
    pushBackS(sList, 20);
    cout << "Исходный список: "; printSList(sList);
    pushFrontS(sList, 5);
    pushBackS(sList, 50);
    insertAtS(sList, 2, 99);
    cout << "После вставки в начало (5), конец (50) и по индексу 2 (99): "; printSList(sList);
    insertBeforeValS(sList, 40, 35);
    insertAfterValS(sList, 40, 45);
    cout << "После вставки 35 ДО 40 и 45 ПОСЛЕ 40: "; printSList(sList);
    deleteKS(sList, 1, 2);
    cout << "После удаления 2 элементов с индекса 1: "; printSList(sList);
    insertKS(sList, 1, 2, 70);
    cout << "После добавления 2 элементов (70, 71) с индекса 1: "; printSList(sList);
    insertionSortS(sList);
    cout << "После сортировки вставками: "; printSList(sList);
    clearSList(sList);
    cout << "После очистки памяти: "; printSList(sList);

    cout << "2. ДВУНАПРАВЛЕННЫЙ СПИСОК " << endl;
    DNode* dList = nullptr;
    pushBackD(dList, 30);
    pushBackD(dList, 10);
    pushBackD(dList, 40);
    pushBackD(dList, 20);
    cout << "Исходный список: "; printDList(dList);
    pushFrontD(dList, 5);
    pushBackD(dList, 50);
    insertAtD(dList, 2, 99);
    cout << "После вставки в начало (5), конец (50) и по индексу 2 (99): "; printDList(dList);

    insertBeforeValD(dList, 40, 35);
    insertAfterValD(dList, 40, 45);
    cout << "После вставки 35 ДО 40 и 45 ПОСЛЕ 40: "; printDList(dList);

    deleteKD(dList, 1, 2);
    cout << "После удаления 2 элементов с индекса 1: "; printDList(dList);
    insertKD(dList, 1, 2, 70);
    cout << "После добавления 2 элементов (70, 71) с индекса 1: "; printDList(dList);
    insertionSortD(dList);
    cout << "После сортировки вставками: "; printDList(dList);
    clearDList(dList);
    cout << "После очистки памяти: "; printDList(dList);
    return 0;
    }