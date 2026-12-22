#include <iostream>
using namespace std;

struct Node 
{
    int data;
    Node* next;
    Node(int v) { data = v; next = nullptr; }
};

struct List 
{
    Node* head;
    Node* tail;
    int size;

    List() { head = nullptr; tail = nullptr; size = 0; }

    void pushfront(int n) 
    {
        Node* temp = new Node(n);
        if (head == nullptr) 
        {
            head = tail = temp;
        } else {
            temp->next = head;
            head = temp;
        }
        ++size;
    }

    void pushback(int n) 
    {
        Node* temp = new Node(n);
        if (head == nullptr) 
        {
            head = tail = temp;
        } 
        else 
        {
            tail->next = temp;
            tail = temp;
        }
        ++size;
    }

    void popfront() 
    {
        if (head == nullptr) return;
        Node* temp = head;
        head = head->next;
        delete temp;
        --size;
        if (head == nullptr) tail = nullptr;
    }

    void popback() 
    {
        if (head == nullptr) return;
        if (head->next == nullptr) {
            delete head;
            head = tail = nullptr;
            size = 0;
            return;
        }
        Node* temp = head;
        while (temp->next != tail) temp = temp->next;
        delete tail;
        tail = temp;
        tail->next = nullptr;
        --size;
    }

    Node* getAt(int k) 
    {
        if (k < 0 || k >= size) return nullptr;
        Node* temp = head;
        for (int i = 0; i < k; ++i) {
            temp = temp->next;
        }
        return temp;
    }

    void incert(int k, int n) 
    {
        if (k < 0 || k > size) {
            cout << "Некорректный индекс!" << endl;
            return;
        }
        if (k == 0) { pushfront(n); return; }
        if (k == size) { pushback(n); return; }

        Node* element = getAt(k - 1);
        Node* temp = new Node(n);
        temp->next = element->next;
        element->next = temp;
        ++size;
    }

    void previncert(int k, int n) 
    {
        if (k < 0 || k >= size) 
        {
            cout << "Некорректный индекс!" << endl;
            return;
        }
        incert(k, n); 
    }

    void postincert(int k, int n) 
    {
        if (k < 0 || k >= size) 
        {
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
        if (ind == 0) 
        {
            for (int i = 0; i < col; ++i) popfront();
            return;
        }

        Node* prev = getAt(ind - 1);
        Node* curr = prev->next;
        for (int i = 0; i < col; ++i) 
        {
            Node* todel = curr;
            curr = curr->next;
            delete todel;
            --size;
        }
        prev->next = curr;
        if (curr == nullptr) tail = prev;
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
        Node* sorted = nullptr;
        Node* current = head;
        int step = 1;

        cout << endl;
        while (current != nullptr) 
        {
            Node* nextNode = current->next;
            if (sorted == nullptr || sorted->data >= current->data) 
            {
                current->next = sorted;
                sorted = current;
            } else {
                Node* temp = sorted;
                while (temp->next != nullptr && temp->next->data < current->data) 
                {
                    temp = temp->next;
                }
                current->next = temp->next;
                temp->next = current;
            }
            current = nextNode;

            cout << "Шаг " << step++ << ": ";
            for (Node* p = sorted; p != nullptr; p = p->next) cout << p->data << " ";
            cout << "| ";
            for (Node* p = current; p != nullptr; p = p->next) cout << p->data << " ";
            cout << endl;
        }
        head = sorted;
        tail = head;
        while (tail->next != nullptr) tail = tail->next;
        cout << "Итог: ";
    }

    void couter() 
    {
        if (head == nullptr) 
        {
            cout << "Список пуст" << endl;
            return;
        }
        for (Node* i = head; i != nullptr; i = i->next) {
            cout << i->data << " ";
        }
        cout << endl;
    }

    void del() {
        while (head != nullptr) popfront();
    }
};


struct DNode 
{
    int data;
    DNode* next;
    DNode* prev;
    DNode(int v) { data = v; next = nullptr; prev = nullptr; }
};

struct DList 
{
    DNode* head;
    DNode* tail;
    int size;

    DList() { head = nullptr; tail = nullptr; size = 0; }

    void pushfront(int n) 
    {
        DNode* temp = new DNode(n);
        if (head == nullptr) {
            head = tail = temp;
        } else {
            temp->next = head;
            head->prev = temp;
            head = temp;
        }
        ++size;
    }

    void pushback(int n) 
    {
        DNode* temp = new DNode(n);
        if (head == nullptr) {
            head = tail = temp;
        } else {
            tail->next = temp;
            temp->prev = tail;
            tail = temp;
        }
        ++size;
    }

    void popfront() 
    {
        if (head == nullptr) return;
        DNode* temp = head;
        head = head->next;
        if (head != nullptr) head->prev = nullptr;
        else tail = nullptr;
        delete temp;
        --size;
    }

    void popback() 
    {
        if (tail == nullptr) return;
        DNode* temp = tail;
        tail = tail->prev;
        if (tail != nullptr) tail->next = nullptr;
        else head = nullptr;
        delete temp;
        --size;
    }

    DNode* getAt(int k) 
    {
        if (k < 0 || k >= size) return nullptr;
        DNode* temp = head;
        for (int i = 0; i < k; ++i) {
            temp = temp->next;
        }
        return temp;
    }

    void incert(int k, int n) 
    {
        if (k < 0 || k > size) 
        {
            cout << "Некорректный индекс!" << endl;
            return;
        }
        if (k == 0) { pushfront(n); return; }
        if (k == size) { pushback(n); return; }

        DNode* right = getAt(k);
        DNode* left = right->prev;
        DNode* temp = new DNode(n);

        temp->prev = left;
        temp->next = right;
        left->next = temp;
        right->prev = temp;
        ++size;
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

        DNode* curr = getAt(ind);
        for (int i = 0; i < col; ++i) {
            DNode* todel = curr;
            curr = curr->next;
            if (todel->prev != nullptr) todel->prev->next = todel->next;
            else head = todel->next;
            if (todel->next != nullptr) todel->next->prev = todel->prev;
            else tail = todel->prev;
            delete todel;
            --size;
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
        for (int i = 0; i < k; ++i) {
            int n;
            cin >> n;
            incert(ind, n);
            ++ind;
        }
    }

    void sorter() {
        if (head == nullptr || head->next == nullptr) return;
        DNode* sorted = nullptr;
        DNode* current = head;
        int step = 1;

        cout << endl;
        while (current != nullptr) 
        {
            DNode* nextNode = current->next;
            current->prev = current->next = nullptr;

            if (sorted == nullptr) 
            {
                sorted = current;
            } else if (sorted->data >= current->data) {
                current->next = sorted;
                sorted->prev = current;
                sorted = current;
            } else {
                DNode* temp = sorted;
                while (temp->next != nullptr && temp->next->data < current->data) {
                    temp = temp->next;
                }
                current->next = temp->next;
                if (temp->next != nullptr) temp->next->prev = current;
                temp->next = current;
                current->prev = temp;
            }
            current = nextNode;

            cout << "Шаг " << step++ << ": ";
            for (DNode* p = sorted; p != nullptr; p = p->next) cout << p->data << " ";
            cout << "| ";
            for (DNode* p = current; p != nullptr; p = p->next) cout << p->data << " ";
            cout << endl;
        }
        head = sorted;
        tail = head;
        while (tail->next != nullptr) tail = tail->next;
        cout << "Итог: ";
    }

    void couter() 
    {
        if (head == nullptr) {
            cout << "Список пуст" << endl;
            return;
        }

for (DNode* i = head; i != nullptr; i = i->next) {
cout << i->data << " ";
}
cout << endl;
}
void del()
{
    while (head != nullptr) popfront();
}
};
int main() {
    setlocale(LC_ALL, ".65001");
    int k, val, ind, col;
    cout << "=== ОДНОНАПРАВЛЕННЫЙ СПИСОК ===" << endl;
    List sList;
    cout << "Введите начальное количество элементов: ";
    cin >> k;
    cout << "Введите элементы: ";
    for (int i = 0; i < k; ++i)
    {
    cin >> val;
    sList.pushback(val);
    }
    cout << "Исходный список: "; sList.couter();
    cout << "\nДобавление в начало (значение): "; cin >> val;
    sList.pushfront(val); sList.couter();
    cout << "Добавление в конец (значение): "; cin >> val;
    sList.pushback(val); sList.couter();
    cout << "Добавление по индексу (индекс значение): "; cin >> ind >> val;
    sList.incert(ind, val); sList.couter();
    cout << "Добавление ПЕРЕД индексом (индекс значение): "; cin >> ind >> val;
    sList.previncert(ind, val); sList.couter();
    cout << "Добавление ПОСЛЕ индексом (индекс значение): "; cin >> ind >> val;
    sList.postincert(ind, val); sList.couter();
    cout << "Удаление k элементов (количество индекс): "; cin >> col >> ind;
    sList.deleter(col, ind); sList.couter();
    cout << "Добавление k элементов (количество индекс): "; cin >> col >> ind;
    sList.newelements(col, ind); sList.couter();
    cout << "Сортировка методом вставки: ";
    sList.sorter(); sList.couter();
    sList.del();
    cout << "После удаления списка: "; sList.couter();
    cout << "\n=== ДВУНАПРАВЛЕННЫЙ СПИСОК ===" << endl;
    DList dList;
    cout << "Введите начальное количество элементов: ";
    cin >> k;
    cout << "Введите элементы: ";
    for (int i = 0; i < k; ++i) {
    cin >> val;
    dList.pushback(val);
    }
    cout << "Исходный список: "; dList.couter();
    cout << "\nДобавление в начало (значение): "; cin >> val;
    dList.pushfront(val); dList.couter();
    cout << "Добавление в конец (значение): "; cin >> val;
    dList.pushback(val); dList.couter();
    cout << "Добавление по индексу (индекс значение): "; cin >> ind >> val;
    dList.incert(ind, val); dList.couter();
    cout << "Добавление ПЕРЕД индексом (индекс значение): "; cin >> ind >> val;
    dList.previncert(ind, val); dList.couter();
    cout << "Добавление ПОСЛЕ индексом (индекс значение): "; cin >> ind >> val;
    dList.postincert(ind, val); dList.couter();
    cout << "Удаление k элементов (количество индекс): "; cin >> col >> ind;
    dList.deleter(col, ind); dList.couter();
    cout << "Добавление k элементов (количество индекс): "; cin >> col >> ind;
    dList.newelements(col, ind); dList.couter();
    cout << "Сортировка методом вставки: ";
    dList.sorter(); dList.couter();
    dList.del();
    cout << "После удаления списка: "; dList.couter();
    return 0;
}