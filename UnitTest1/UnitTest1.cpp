#include "pch.h"
#include "CppUnitTest.h"
#include "../Student.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(TestSortAndBinSearch_LevelB)
        {
            int N = 3;
            Student* p = new Student[N];

            p[0].prizv = "Ivanov";
            p[0].spec = KN;
            p[0].gradeProg = 5;

            p[1].prizv = "Petrov";
            p[1].spec = INF;
            p[1].gradeNumMethods = 3;


            p[2].prizv = "Sidorov";
            p[2].spec = ME;
            p[2].gradePedagogy = 4;

            Sort(p, N);

            int index = BinSearch(p, N, "Sidorov", ME, 4);

            Assert::AreEqual(1, index);

            Assert::AreEqual(string("Sidorov"), p[index].prizv);

            delete[] p;
        }
    };
}