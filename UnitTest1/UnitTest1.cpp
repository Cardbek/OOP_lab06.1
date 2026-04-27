#include "pch.h"
#include "CppUnitTest.h"
#include <stdexcept>
#include "../lab6.1/Array.h" 
#include "../lab6.1/Array.cpp" 
#include "../lab6.1/Source.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

Array processArray(double* arr, int n);

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestArrayPushBackAndSize)
		{
			Array arr(2); 
			Assert::AreEqual((Array::size_type)2, arr.size());

			arr.push_back(10.5); 

			Assert::AreEqual((Array::size_type)3, arr.size());
			Assert::AreEqual(10.5, arr[2]);
		}

		TEST_METHOD(TestArrayOutOfRange)
		{
			Array arr(3);

			// Намагаємось звернутися до 5-го індексу при розмірі 3
			auto func = [&] { arr[5]; };

			// Очікуємо, що буде викинуто out_of_range
			Assert::ExpectException<std::out_of_range>(func);
		}

		// 3. Тест головної логіки індивідуального завдання (processArray)
		TEST_METHOD(TestProcessArrayLogic)
		{
			// Arrange (Підготовка даних - беремо ті самі числа, що ти наводив у прикладі)
			const int n = 7;
			double input[n] = { -16, 22, -29, 26, -33, -27, 22 };

			// Act (Виконання функції)
			Array result = processArray(input, n);

			// Assert (Перевірка результатів)

			// Розмір має бути n + 2 (7 + 2 = 9), бо дописано суму і середнє
			Assert::AreEqual((Array::size_type)9, result.size());

			// Перевірка парних чисел (мають залишитись без змін)
			Assert::AreEqual(-16.0, result[0]);
			Assert::AreEqual(22.0, result[1]);
			Assert::AreEqual(26.0, result[3]);
			Assert::AreEqual(22.0, result[6]);

			// Перевірка дописаних значень у кінці масиву
			Assert::AreEqual(-35.0, result[7]); // Сума
			Assert::AreEqual(25.0, result[8]);  // Середнє арифметичне модулів

			// Перевірка непарних чисел (мають бути поділені на 25)
			// Оскільки це тип double, використовуємо третій параметр - дохибку (0.001)
			Assert::AreEqual(-1.16, result[2], 0.001); // -29 / 25
			Assert::AreEqual(-1.32, result[4], 0.001); // -33 / 25
			Assert::AreEqual(-1.08, result[5], 0.001); // -27 / 25
		}

		// 4. Тест для перевірки роботи з пустим або некоректним розміром
		TEST_METHOD(TestProcessArrayEmptyOrInvalid)
		{
			// Використовуємо nullptr замість масиву нульового розміру
			double* emptyArr = nullptr;
			Array result = processArray(emptyArr, 0);

			// За логікою нашої функції, якщо n <= 0, повертається масив розміром 1
			Assert::AreEqual((Array::size_type)1, result.size());
		}
	};
}