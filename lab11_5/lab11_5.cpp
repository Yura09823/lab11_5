#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstring>
#include <Windows.h>

using namespace std;

const int MAX_STUDENTS = 5;

struct Teacher {
    char surname[51];
    char position[51];
    double salary;
};

struct Student {
    char surname[51];
    double avgGrade;
    double scholarship;
};

struct DisciplineRecord {
    Teacher teacher;
    char disciplineName[51];
    Student students[MAX_STUDENTS];
    int studentCount;
};

void Create(const char* fname);
void Print(const char* fname);
void Add(const char* fname);
void Edit(const char* fname);
void RemoveRecord(const char* fname);
void QueryAvgGrade(const char* fname);
void RemoveLowPerformingStudents(const char* fname);
void CalculateScholarshipFund(const char* fname);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fname[100];
    cout << "Введіть ім'я файлу: "; cin >> fname;

    int menuItem;
    do {
        cout << "[1] Створити файл\n[2] Вивести дані\n[3] Доповнити файл\n";
        cout << "[4] Редагувати запис\n";
        cout << "[5] Видалити запис\n";
        cout << "[6] Викладачі з низьким баллом\n";
        cout << "[7] Вилучити студентів (бал < 3)\n";
        cout << "[8] Фонд стипендій за дисципліною\n";
        cout << "[0] Вихід\nВиберіть дію: ";
        if (!(cin >> menuItem)) { cin.clear(); cin.ignore(1000, '\n'); continue; }

        switch (menuItem) {
        case 1: Create(fname); break;
        case 2: Print(fname); break;
        case 3: Add(fname); break;
        case 4: Edit(fname); break;
        case 5: RemoveRecord(fname); break;
        case 6: QueryAvgGrade(fname); break;
        case 7: RemoveLowPerformingStudents(fname); break;
        case 8: CalculateScholarshipFund(fname); break;
        }
    } while (menuItem != 0);

    return 0;
}

DisciplineRecord InputRecord() {
    DisciplineRecord dr;
    cout << "Прізвище викладача: "; cin >> dr.teacher.surname;
    cout << "Посада: "; cin >> dr.teacher.position;
    cout << "Зарплата: "; cin >> dr.teacher.salary;
    cout << "Дисципліна: "; cin >> dr.disciplineName;
    cout << "Кількість студентів (max " << MAX_STUDENTS << "): "; cin >> dr.studentCount;
    for (int i = 0; i < dr.studentCount; i++) {
        cout << " Студент " << i + 1 << " (прізвище, бал, стипендія): ";
        cin >> dr.students[i].surname >> dr.students[i].avgGrade >> dr.students[i].scholarship;
    }
    return dr;
}

void Create(const char* fname) {
    ofstream fout(fname, ios::binary | ios::trunc);
    char ch;
    do {
        DisciplineRecord dr = InputRecord();
        fout.write((char*)&dr, sizeof(DisciplineRecord));
        cout << "Продовжити? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
}

void Print(const char* fname) {
    ifstream fin(fname, ios::binary);
    if (!fin) { cout << "Помилка відкриття файлу!\n"; return; }
    DisciplineRecord dr;
    int i = 0;
    cout << "\n" << setfill('=') << setw(80) << "" << setfill(' ') << endl;
    while (fin.read((char*)&dr, sizeof(DisciplineRecord))) {
        cout << "[" << i++ << "] Викладач: " << dr.teacher.surname << " | Дисципліна: " << dr.disciplineName << endl;
        for (int j = 0; j < dr.studentCount; j++)
            cout << "   - " << dr.students[j].surname << " (Бал: " << dr.students[j].avgGrade << ")\n";
    }
}

void Add(const char* fname) {
    ofstream fout(fname, ios::binary | ios::app);
    DisciplineRecord dr = InputRecord();
    fout.write((char*)&dr, sizeof(DisciplineRecord));
}

void Edit(const char* fname) {
    fstream f(fname, ios::binary | ios::in | ios::out);
    int index;
    cout << "Номер запису для заміни: "; cin >> index;
    DisciplineRecord dr = InputRecord();
    f.seekp(index * sizeof(DisciplineRecord));
    f.write((char*)&dr, sizeof(DisciplineRecord));
}

void RemoveRecord(const char* fname) {
    ifstream fin(fname, ios::binary);
    ofstream temp("temp.dat", ios::binary);
    int index, current = 0;
    cout << "Номер запису для видалення: "; cin >> index;
    DisciplineRecord dr;
    while (fin.read((char*)&dr, sizeof(DisciplineRecord))) {
        if (current != index) temp.write((char*)&dr, sizeof(DisciplineRecord));
        current++;
    }
    fin.close(); temp.close();
    remove(fname); rename("temp.dat", fname);
}


void QueryAvgGrade(const char* fname) {
    ifstream fin(fname, ios::binary);
    double threshold;
    cout << "Введіть пороговий бал: "; cin >> threshold;
    DisciplineRecord dr;
    while (fin.read((char*)&dr, sizeof(DisciplineRecord))) {
        double sum = 0;
        for (int i = 0; i < dr.studentCount; i++) sum += dr.students[i].avgGrade;
        double avg = (dr.studentCount > 0) ? sum / dr.studentCount : 0;
        if (avg < threshold)
            cout << "Викладач: " << dr.teacher.surname << ", Дисципліна: " << dr.disciplineName << " (Середній бал: " << avg << ")\n";
    }
}

void RemoveLowPerformingStudents(const char* fname) {
    fstream f(fname, ios::binary | ios::in | ios::out);
    DisciplineRecord dr;
    int index = 0;
    while (f.read((char*)&dr, sizeof(DisciplineRecord))) {
        bool modified = false;
        for (int i = 0; i < dr.studentCount; ) {
            if (dr.students[i].avgGrade < 3.0) {
                for (int j = i; j < dr.studentCount - 1; j++) dr.students[j] = dr.students[j + 1];
                dr.studentCount--;
                modified = true;
            }
            else i++;
        }
        if (modified) {
            f.seekp(index * sizeof(DisciplineRecord));
            f.write((char*)&dr, sizeof(DisciplineRecord));
            f.seekg((index + 1) * sizeof(DisciplineRecord));
        }
        index++;
    }
    cout << "Обробка завершена.\n";
}

void CalculateScholarshipFund(const char* fname) {
    ifstream fin(fname, ios::binary);
    char dName[51];
    cout << "Назва дисципліни: "; cin >> dName;
    DisciplineRecord dr;
    double totalFund = 0;
    while (fin.read((char*)&dr, sizeof(DisciplineRecord))) {
        if (strcmp(dr.disciplineName, dName) == 0) {
            for (int i = 0; i < dr.studentCount; i++)
                if (dr.students[i].scholarship > 0) totalFund += dr.students[i].scholarship;
        }
    }
    cout << "Стипендіальний фонд для '" << dName << "': " << totalFund << endl;
}