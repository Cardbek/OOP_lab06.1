#include "Array.h"
#include <iostream>
#include <time.h>
#include <cmath>

using namespace std;

// функція, що приймає звичайний масив як аргумент
// "Розмір звичайного масиву передається як аргумент."
Array processArray(double* arr, int n)
{
    if (n <= 0) return Array(1);

    double sum = 0.0;
    double sum_abs = 0.0;

    for (int i = 0; i < n; i++) {
        sum += arr[i];
        sum_abs += abs(arr[i]);
    }

    //  абсолютна величину середнього арифметичного модулів всіх чисел.
    double avg_abs = sum_abs / n;

    Array result(n);

    for (int i = 0; i < n; i++) {
        double val = arr[i];

        // Поділити всі непарні числа на абсолютну величину середнього арифметичного модулів всіх чисел."
        if (static_cast<int>(val) % 2 != 0) { // Перевірка на непарність
            if (avg_abs != 0) {
                result[i] = val / avg_abs; // Ділимо на середнє
            }
            else {
                result[i] = val;
            }
        }
        else {
            result[i] = val; // Парні числа залишаємо без змін
        }
    }

    // Дописати в масив-результат суму і середнє арифметичне 
    result.push_back(sum);
    result.push_back(avg_abs);

    return result;
}

int main()
{
    srand((unsigned)time(NULL));

    int n;
    cout << "Enter array size (n): ";
    cin >> n;

    if (n <= 0) {
        cout << "Error: Array size must be greater than 0." << endl;
        return 1;
    }

    double* arr = new double[n];

    cout << "Original Array: " << endl;
    for (int i = 0; i < n; i++) {
        // Початковий масив заповнити випадковими числами в діапазоні від –50 до +50."
        arr[i] = -50 + rand() % 101;
        cout << arr[i] << " ";
    }
    cout << "\n\n";

    Array dynamicResult = processArray(arr, n);

    cout << "Processed Dynamic Array (Array class): " << endl;
    cout << dynamicResult; // Вивід кінцевого результату

    delete[] arr;

    cout << "\nPress Enter to exit...";
    cin.ignore();
    cin.get();

    return 0;
}