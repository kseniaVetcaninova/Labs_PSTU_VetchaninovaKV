#include <iostream>
using namespace std;

struct Node 
{
    int data;
    Node* next;
    Node(int v) { data = v; next = nullptr; }
};

struct Queue 
{
    Node* head;
    Node* tail;
    int size;

    Queue() { head = nullptr; tail = nullptr; size = 0; }

    void push(int n) 
    {
        Node* temp = new Node(n);
        if (head == nullptr) {
            head = tail = temp;
        } else {
            tail->next = temp;
            tail = temp;
        }
        ++size;
    }

    void pop() 
    {
        if (head == nullptr) return;
        Node* temp = head;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete temp;
        --size;
    }

    int front() 
    {
        if (head == nullptr) return -1;
        return head->data;
    }
    void incert(int k, int n) 
    {
        if (k < 0 || k > size) {
            cout << "Некорректный индекс!" << endl;
            return;
        }
        Queue tempQueue;
        for (int i = 0; i < k; ++i) 
        {
            tempQueue.push(front());
            pop();
        }
        tempQueue.push(n);
        while (head != nullptr) {
            tempQueue.push(front());
            pop();
        }
        while (tempQueue.head != nullptr) 
        {
            push(tempQueue.front());
            tempQueue.pop();
        }
    }

    void previncert(int k, int n) 
    {
        if (k < 0 || k >= size) {
            cout << "Некорректный индекс!" << endl;
            return;
        }
        incert(k, n);
    }

    void postincert(int k, int n) 
    {
        if (k < 0 || k >= size) {
            cout << "Некорректный индекс!" << endl;
            return;
        }
        incert(k + 1, n);
    }

    void deleter(int col, int ind) 
    {
        if (ind < 0 || ind >= size || col <= 0) 
        {
            cout << "Некорректные параметры удаления!" << endl;
            return;
        }
        if (ind + col > size) col = size - ind;

        Queue tempQueue;
        for (int i = 0; i < ind; ++i) 
        {
            tempQueue.push(front());
            pop();
        }
        for (int i = 0; i < col; ++i) {
            pop();
        }
        while (head != nullptr) {
            tempQueue.push(front());
            pop();
        }
        while (tempQueue.head != nullptr) 
        {
            push(tempQueue.front());
            tempQueue.pop();
        }
    }

    void newelements(int k, int ind) 
    {
        if (ind < 0 || ind > size || k <= 0) 
        {
            cout << "Некорректные параметры вставки!" << endl;
            return;
        }
        cout << "Введите " << k << " элементов: ";
        for (int i = 0; i < k; ++i) 
        {
            int n;
            cin >> n;
            incert(ind, n);
            ++ind;
        }
    }

    void sorter() 
    {
        if (head == nullptr || head->next == nullptr) return;
        Queue sorted;
        int step = 1;

        cout << endl;
        while (head != nullptr) 
        {
            int currVal = front();
            pop();

            int sortedCount = sorted.size;
            bool inserted = false;

            for (int i = 0; i < sortedCount; ++i) 
            {
                int sVal = sorted.front();
                sorted.pop();
                if (!inserted && currVal < sVal) 
                {
                    sorted.push(currVal);
                    inserted = true;
                }
                sorted.push(sVal);
            }
            if (!inserted) sorted.push(currVal);

            cout << "Шаг " << step++ << ": ";
            for (Node* p = sorted.head; p != nullptr; p = p->next) cout << p->data << " ";
            cout << "| ";
            for (Node* p = head; p != nullptr; p = p->next) cout << p->data << " ";
            cout << endl;
        }
        while (sorted.head != nullptr) 
        {
            push(sorted.front());
            sorted.pop();
        }
        cout << "Итог: ";
    }

    void couter() 
    {
        if (head == nullptr) 
        {
            cout << "Очередь пуста" << endl;
            return;
        }
        for (Node* i = head; i != nullptr; i = i->next) {
            cout << i->data << " ";
        }
        cout << endl;
    }

    void del() {
        while (head != nullptr) pop();
    }
};

int main() {
    setlocale(LC_ALL, ".65001");
    int k, val, ind, col;
    Queue sQueue;
    cout << "Введите начальное количество элементов: ";
    cin >> k;
    cout << "Введите элементы: ";
    for (int i = 0; i < k; ++i) {
        cin >> val;
        sQueue.push(val);
    }
    cout << "Исходная очередь (от начала): "; sQueue.couter();
    cout << "\nДобавление в конец (значение): "; cin >> val;
    sQueue.push(val); sQueue.couter();

    cout << "Удаление из начала (pop): " << endl;
    sQueue.pop(); sQueue.couter();

    cout << "Добавление по индексу (индекс значение): "; cin >> ind >> val;
    sQueue.incert(ind, val); sQueue.couter();

    cout << "Добавление ПЕРЕД индексом (индекс значение): "; cin >> ind >> val;
    sQueue.previncert(ind, val); sQueue.couter();

    cout << "Добавление ПОСЛЕ индекса (индекс значение): "; cin >> ind >> val;
    sQueue.postincert(ind, val); sQueue.couter();

    cout << "Удаление k элементов (количество индекс): "; cin >> col >> ind;
    sQueue.deleter(col, ind); sQueue.couter();

    cout << "Добавление k элементов (количество индекс): "; cin >> col >> ind;
    sQueue.newelements(col, ind); sQueue.couter();

    cout << "Сортировка методом вставки: ";
    sQueue.sorter(); sQueue.couter();
    sQueue.del();
    cout << "После удаления очереди: "; sQueue.couter();

    return 0;
}
