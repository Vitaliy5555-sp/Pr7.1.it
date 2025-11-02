#include <iostream>
#include <iomanip>
#include <time.h>
#include <Windows.h>
using namespace std;

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High);
void Print(int** a, const int rowCount, const int colCount);
void Sort(int** a, const int rowCount, const int colCount);
void Change(int** a, const int row1, const int row2, const int colCount);
void Calc(int** a, const int rowCount, const int colCount, int& S, int& k);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    srand((unsigned)time(0));

    const int Low = 9;
    const int High = 61;
    const int rowCount = 7;
    const int colCount = 6;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    // 1. Формування матриці
    Create(a, rowCount, colCount, Low, High);
    cout << "Початкова матриця:" << endl;
    Print(a, rowCount, colCount);

    // 2. Обчислення кількості, суми та заміна елементів
    int S = 0;
    int k = 0;
    Calc(a, rowCount, colCount, S, k);
    cout << "Після заміни елементів (критерій):" << endl;
    Print(a, rowCount, colCount);
    cout << "Сума = " << S << endl;
    cout << "Кількість = " << k << endl;

    // 3. Сортування за ключами ↑↓↓
    Sort(a, rowCount, colCount);
    cout << "Після сортування рядків :" << endl;
    Print(a, rowCount, colCount);

    // Звільнення пам'яті
    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

// --- Створення матриці ---
void Create(int** a, const int rowCount, const int colCount, const int Low, const int High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

// --- Виведення матриці ---
void Print(int** a, const int rowCount, const int colCount)
{
    cout << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(4) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

// --- Обчислення критерію ---
void Calc(int** a, const int rowCount, const int colCount, int& S, int& k)
{
    S = 0;
    k = 0;
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
        {
            int sumIndex = i + j;  // сума індексів
            if (a[i][j] % 2 != 0 && sumIndex % 7 == 0)
            {
                S += a[i][j];
                k++;
                a[i][j] = 0; // заміна на нуль
            }
        }
}

// --- Сортування рядків за ключами ↑↓↓ ---
void Sort(int** a, const int rowCount, const int colCount)
{
    for (int i0 = 0; i0 < rowCount - 1; i0++)
        for (int i1 = 0; i1 < rowCount - i0 - 1; i1++)
        {
            if (
                (a[i1][0] > a[i1 + 1][0]) || // ↑ перший стовпчик
                (a[i1][0] == a[i1 + 1][0] && a[i1][1] < a[i1 + 1][1]) || // ↓ другий
                (a[i1][0] == a[i1 + 1][0] && a[i1][1] == a[i1 + 1][1] && a[i1][2] < a[i1 + 1][2]) // ↓ третій
                )
                Change(a, i1, i1 + 1, colCount);
        }
}

// --- Обмін рядків ---
void Change(int** a, const int row1, const int row2, const int colCount)
{
    int tmp;
    for (int j = 0; j < colCount; j++)
    {
        tmp = a[row1][j];
        a[row1][j] = a[row2][j];
        a[row2][j] = tmp;
    }
}
