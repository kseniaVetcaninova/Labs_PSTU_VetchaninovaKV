#include <iostream>
#include <stdio.h>
#include <windows.h>

using namespace std;
const char* FILENAME = "schoolchildren.bin";
const char* TEMP_FILENAME = "temp.bin";
struct schoolchild
{
    char fio[100];
    int grade;
    char phone[25];
    int marks[4];

};

schoolchild inputschoolchild();
void createFile(const char* filename, int count);
void printFile(const char* filename);
bool hasBadMark(const schoolchild& s);
void deleteWithBadMarks(const char* filename);
void addToBeginning(const char* filename, const schoolchild& newRecord);

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    int n;
    cout << "Введите количество школьников: ";
    cin >> n;
    cin.ignore();
    createFile(FILENAME, n);
    cout << "Исходное содержимое файла" << endl;
    printFile(FILENAME);
    cout << "Удаление учеников с двойками" << endl;
    deleteWithBadMarks(FILENAME);
    printFile(FILENAME);
    cout << "Добавление нового ученика в начало файла" << endl;
    schoolchild newStudent = inputschoolchild();
    addToBeginning(FILENAME, newStudent);
    cout << "Итоговое содержимое файла" << endl;
    printFile(FILENAME);
    return 0;
}

schoolchild inputschoolchild()
{
    schoolchild s;
    cout << "Введите ФИО: ";
    cin.getline(s.fio, 100);
    cout << "Введите класс: ";
    cin >> s.grade;
    cin.ignore();
    cout << "Введите номер телефона: ";
    cin.getline(s.phone, 25);
    cout << "Введите 4 оценки через пробел (математика, физика, русский, литература): ";
    for (int i = 0; i < 4; i++) {
        cin >> s.marks[i];
    }
    cin.ignore();
    return s;
}

void createFile(const char* filename, int count)
{
    FILE* f = fopen(filename, "wb");
    if (!f) 
    {
        perror("Ошибка открытия файла для записи");
        exit(1);
    }

    for (int i = 0; i < count; i++) 
    {
        schoolchild s = inputschoolchild();
        if (fwrite(&s, sizeof(schoolchild), 1, f) != 1) 
        {
            perror("Ошибка записи в файл");
            fclose(f);
            exit(1);
        }
    }

    if (fclose(f) != 0)
        perror("Ошибка закрытия файла");
}

void printFile(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (!f) {
        perror("Ошибка открытия файла для чтения");
        return;
    }
    schoolchild s;
    int index = 1;
    bool isEmpty = true;

    while (fread(&s, sizeof(schoolchild), 1, f) == 1) 
    {
        isEmpty = false;
        cout << index++ << ". ФИО: " << s.fio
             << " | Класс: " << s.grade
             << " | Тел.: " << s.phone
             << " | Оценки (М/Ф/Р/Л): "
             << s.marks[0] << ", " << s.marks[1] << ", "
             << s.marks[2] << ", " << s.marks[3] << endl;
    }

    if (ferror(f))
        perror("Ошибка чтения из файла");
    if (isEmpty)
        cout << "Файл пуст.\n";
    if (fclose(f) != 0) 
        perror("Ошибка закрытия файла");
}

bool hasBadMark(const schoolchild& s) 
{
    for (int i = 0; i < 4; i++) 
    {
        if (s.marks[i] == 2) 
            return true;
    }
    return false;
}

void deleteWithBadMarks(const char* filename) 
{
    FILE* f = fopen(filename, "rb");
    if (!f) 
    {
        perror("Ошибка открытия исходного файла для удаления");
        return;
    }

    FILE* temp = fopen(TEMP_FILENAME, "wb");
    if (!temp) 
    {
        perror("Ошибка создания временного файла");
        fclose(f);
        return;
    }

    schoolchild s;
    int deletedCount = 0;

    while (fread(&s, sizeof(schoolchild), 1, f) == 1) 
    {
        if (!hasBadMark(s)) 
        {
            if (fwrite(&s, sizeof(schoolchild), 1, temp) != 1) 
            {
                perror("Ошибка записи во временный файл");
                fclose(f);
                fclose(temp);
                return;
            }
        } else 
            deletedCount++;
    }

    if (ferror(f)) 
        perror("Ошибка чтения при фильтрации файла");
    fclose(f);
    fclose(temp);
    if (remove(filename) != 0) 
    {
        perror("Ошибка удаления старого файла");
        return;
    }
    if (rename(TEMP_FILENAME, filename) != 0) 
    {
        perror("Ошибка переименования временного файла");
        return;
    }
    cout << "Удалено записей: " << deletedCount << endl;
}

void addToBeginning(const char* filename, const schoolchild& newRecord) 
{
    FILE* f = fopen(filename, "rb");
    if (!f) 
    {
        perror("Ошибка открытия исходного файла для добавления");
        return;
    }

    FILE* temp = fopen(TEMP_FILENAME, "wb");
    if (!temp) 
    {
        perror("Ошибка создания временного файла");
        fclose(f);
        return;
    }
    if (fwrite(&newRecord, sizeof(schoolchild), 1, temp) != 1) 
    {
        perror("Ошибка записи нового элемента");
        fclose(f);
        fclose(temp);
        return;
    }

    schoolchild s;
    while (fread(&s, sizeof(schoolchild), 1, f) == 1) 
    {
        if (fwrite(&s, sizeof(schoolchild), 1, temp) != 1) 
        {
            perror("Ошибка копирования старых записей");
            fclose(f);
            fclose(temp);
            return;
        }
    }

    if (ferror(f)) 
        perror("Ошибка чтения исходного файла при добавлении");
    fclose(f);
    fclose(temp);
    if (remove(filename) != 0) 
    {
        perror("Ошибка удаления старого файла");
        return;
    }
    if (rename(TEMP_FILENAME, filename) != 0) 
    {
        perror("Ошибка переименования временного файла");
        return;
    }
}
