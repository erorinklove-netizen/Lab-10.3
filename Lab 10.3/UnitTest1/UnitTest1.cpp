#include "pch.h"
#include "CppUnitTest.h"
#include <string> 

using namespace std;
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

// Копія логіки для тестування
bool isMatchTest(string a, string b) {
    return a == b;
}

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:
        TEST_METHOD(TestSearchSuccess)
        {
            Assert::IsTrue(isMatchTest("Bread", "Bread"));
        }

        TEST_METHOD(TestSearchFailure)
        {
            Assert::IsFalse(isMatchTest("Bread", "Milk"));
        }
    };
}