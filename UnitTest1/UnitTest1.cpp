#include "pch.h"
#include "CppUnitTest.h"
#include "../Pr7.1.it/Pr7.1.it.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
        TEST_METHOD(Test_Calc)
        {
            const int rows = 3, cols = 3;
            int** a = new int* [rows];
            for (int i = 0; i < rows; i++)
                a[i] = new int[cols];

            
            a[0][0] = 11; a[0][1] = 2; a[0][2] = 4;
            a[1][0] = 3;  a[1][1] = 5; a[1][2] = 6;
            a[2][0] = 7;  a[2][1] = 8; a[2][2] = 9;

            int S = 0, k = 0;
            Calc(a, rows, cols, S, k);

            Assert::AreEqual(11, S);
            Assert::AreEqual(1, k);
            Assert::AreEqual(0, a[0][0]);

            for (int i = 0; i < rows; i++) delete[] a[i];
            delete[] a;
        }

        // --- Тест функції Change ---
        TEST_METHOD(Test_Change)
        {
            const int rows = 2, cols = 3;
            int** a = new int* [rows];
            for (int i = 0; i < rows; i++)
                a[i] = new int[cols];

            a[0][0] = 1; a[0][1] = 2; a[0][2] = 3;
            a[1][0] = 4; a[1][1] = 5; a[1][2] = 6;

            Change(a, 0, 1, cols);

            Assert::AreEqual(4, a[0][0]);
            Assert::AreEqual(5, a[0][1]);
            Assert::AreEqual(6, a[0][2]);
            Assert::AreEqual(1, a[1][0]);
            Assert::AreEqual(2, a[1][1]);
            Assert::AreEqual(3, a[1][2]);

            for (int i = 0; i < rows; i++) delete[] a[i];
            delete[] a;
        }

        // --- Тест функції Sort ---
        TEST_METHOD(Test_Sort)
        {
            const int rows = 3, cols = 4;
            int** a = new int* [rows];
            for (int i = 0; i < rows; i++)
                a[i] = new int[cols];

            
            a[0][0] = 5; a[0][1] = 8; a[0][2] = 7;
            a[1][0] = 2; a[1][1] = 9; a[1][2] = 5;
            a[2][0] = 5; a[2][1] = 3; a[2][2] = 9;

            Sort(a, rows, cols);

            // Перевірка сортування
            Assert::IsTrue(a[0][0] <= a[1][0]);
            Assert::IsTrue(a[1][0] <= a[2][0]);
            if (a[0][0] == a[1][0])
                Assert::IsTrue(a[0][1] >= a[1][1]);

            for (int i = 0; i < rows; i++) delete[] a[i];
            delete[] a;
        }
	};
}
