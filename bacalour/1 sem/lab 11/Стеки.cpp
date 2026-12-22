#include <iostream>
using namespace std;

struct Node 
{
    int data;
    Node* next;
    Node(int v) { data = v; next = nullptr; }
};

struct Stack 
{
    Node* top;
    int size;

    Stack() { top = nullptr; size = 0; }

    void push(int n) 
    {
        Node* temp = new Node(n);
        temp->next = top;
        top = temp;
        ++size;
    }

    void pop() 
    {
        if (top == nullptr) return;
        Node* temp = top;
        top = top->next;
        delete temp;
        --size;
    }

    int peek() 
    {
        if (top == nullptr) return -1;
        return top->data;
    }
    void incert(int k, int n) 
    {
        if (k < 0 || k > size) 
        {
            cout << "Некорректный индекс!" << endl;
            return;
        }
        Stack tempStack;
        for (int i = 0; i < k; ++i) 
        {
            tempStack.push(peek());
            pop();
        }
        push(n);
        while (tempStack.top != nullptr) 
        {
            push(tempStack.peek());
            tempStack.pop();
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
        if (ind < 0 || ind >= size || col <= 0) {
            cout << "Некорректные параметры удаления!" << endl;
            return;
        }
        if (ind + col > size) col = size - ind;

        Stack tempStack;
        for (int i = 0; i < ind; ++i) 
        {
            tempStack.push(peek());
            pop();
        }
        for (int i = 0; i < col; ++i) {
            pop();
        }
        while (tempStack.top != nullptr) 
        {
            push(tempStack.peek());
            tempStack.pop();
        }
    }

    void newelements(int k, int ind) 
    {
        if (ind < 0 || ind > size || k <= 0) {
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
        if (top == nullptr || top->next == nullptr) return;
        Stack sorted;
        Stack buffer;
        int step = 1;

        cout << endl;
        while (top != nullptr) 
        {
            int currVal = peek();
            pop();

            while (sorted.top != nullptr && sorted.peek() > currVal) 
            {
                buffer.push(sorted.peek());
                sorted.pop();
            }
            sorted.push(currVal);

            while (buffer.top != nullptr) 
            {
                sorted.push(buffer.peek());
                buffer.pop();
            }

            cout << "Шаг " << step++ << ": ";
            for (Node* p = sorted.top; p != nullptr; p = p->next) cout << p->data << " ";
            cout << "| ";
            for (Node* p = top; p != nullptr; p = p->next) cout << p->data << " ";
            cout << endl;
        }
        while (sorted.top != nullptr) {
            buffer.push(sorted.peek());
            sorted.pop();
        }
        while (buffer.top != nullptr) {
            push(buffer.peek());
            buffer.pop();
        }
        cout << "Итог: ";
    }

    void couter() 
    {
        if (top == nullptr) 
        {
            cout << "Стек пуст" << endl;
            return;
        }
        for (Node* i = top; i != nullptr; i = i->next) {
            cout << i->data << " ";
        }
        cout << endl;
    }

    void del() {
        while (top != nullptr) pop();
    }
};

int main() {
    setlocale(LC_ALL, ".65001");
    int k, val, ind, col;
    Stack sStack;
    cout << "Введите начальное количество элементов: ";
    cin >> k;
    cout << "Введите элементы: ";
    for (int i = 0; i < k; ++i) {
        cin >> val;
        sStack.push(val);
    }
    cout << "Исходный стек (от вершины): "; sStack.couter();

    cout << "\nДобавление на вершину (значение): "; cin >> val;
    sStack.push(val); sStack.couter();

    cout << "Удаление с вершины (pop): " << endl;
    sStack.pop(); sStack.couter();

    cout << "Добавление по индексу (индекс значение): "; cin >> ind >> val;
    sStack.incert(ind, val); sStack.couter();

    cout << "Добавление ПЕРЕД индексом (индекс значение): "; cin >> ind >> val;
    sStack.previncert(ind, val); sStack.couter();

    cout << "Добавление ПОСЛЕ индекса (индекс значение): "; cin >> ind >> val;
    sStack.postincert(ind, val); sStack.couter();

    cout << "Удаление k элементов (количество индекс): "; cin >> col >> ind;
    sStack.deleter(col, ind); sStack.couter();

    cout << "Добавление k элементов (количество индекс): "; cin >> col >> ind;
    sStack.newelements(col, ind); sStack.couter();

    cout << "Сортировка методом вставки: ";
    sStack.sorter(); sStack.couter();

    sStack.del();
    cout << "После удаления стека: "; sStack.couter();
    return 0;
}
