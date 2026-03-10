#include "pch.h"
#include "CppUnitTest.h"
#include "../lab1.4/Header.h" // Шлях до вашого заголовочного файлу

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace FunctionUnitTest
{
	TEST_CLASS(FunctionUnitTest)
	{
	public:

		// Тест методу Calculate: перевірка обчислення значення P(x) = a0 + a1*x + a2*x^2
		TEST_METHOD(TestCalculate)
		{
			Function f;
			double coeffs[] = { 1.0, 2.0, 3.0 }; // 1 + 2x + 3x^2
			f.Init(2, coeffs);

			// Для x = 1: 1 + 2(1) + 3(1)^2 = 6
			double expected = 6.0;
			double actual = f.Calculate(1.0);

			Assert::AreEqual(expected, actual, 0.0001);
		}

		// Тест методу Add: перевірка додавання двох многочленів
		TEST_METHOD(TestAdd)
		{
			Function f1, f2;
			double c1[] = { 1.0, 2.0 }; // 1 + 2x
			double c2[] = { 3.0, 4.0 }; // 3 + 4x
			f1.Init(1, c1);
			f2.Init(1, c2);

			Function result = f1.Add(f2); // Очікуємо (1+3) + (2+4)x = 4 + 6x

			Assert::AreEqual(4.0, result.GetA(0), 0.0001);
			Assert::AreEqual(6.0, result.GetA(1), 0.0001);
			Assert::AreEqual(1, result.GetN());
		}

		// Тест методу Mul: перевірка множення многочленів
		TEST_METHOD(TestMultiply)
		{
			Function f1, f2;
			double c1[] = { 1.0, 1.0 }; // (1 + x)
			double c2[] = { 2.0, 3.0 }; // (2 + 3x)
			f1.Init(1, c1);
			f2.Init(1, c2);

			// (1 + x)(2 + 3x) = 2 + 3x + 2x + 3x^2 = 2 + 5x + 3x^2
			Function result = f1.Mul(f2);

			Assert::AreEqual(2.0, result.GetA(0), 0.0001);
			Assert::AreEqual(5.0, result.GetA(1), 0.0001);
			Assert::AreEqual(3.0, result.GetA(2), 0.0001);
			Assert::AreEqual(2, result.GetN());
		}

		// Тест методів доступу (контроль коректності аргументів)
		TEST_METHOD(TestSetters)
		{
			Function f;
			f.SetN(2);
			f.SetA(0, 10.5);
			f.SetA(5, 100.0); // Індекс за межами (має ігноруватися або оброблятися)

			Assert::AreEqual(10.5, f.GetA(0));
			Assert::AreEqual(0.0, f.GetA(5)); // Поза межами має повертати 0 за логікою класу
		}
	};
}