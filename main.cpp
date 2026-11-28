#include <iostream>
#include <vector>
#include <climits>
#include <cmath>
#include <cassert>

class AlgorithmHelper {
public:
    // 1. Пошук мінімального елементу масиву позитивних чисел
    // Повертає -1, якщо масив порожній або містить непозитивні числа (<= 0)
    static int findMinPositive(const std::vector<int>& array) {
        if (array.empty()) {
            return -1;
        }
        int minVal = INT_MAX;
        for (int item : array) {
            if (item <= 0) {
                return -1; // Негативний сценарій: число не позитивне
            }
            if (item < minVal) {
                minVal = item;
            }
        }
        return minVal;
    }

    // 2. Розрахунок суми елементів масиву, який може складатися лише з від’ємних чисел
    // Повертає 0 у разі помилки (масив порожній або містить числа >= 0)
    static int sumNegativeArray(const std::vector<int>& array) {
        if (array.empty()) {
            return 0;
        }
        int sum = 0;
        for (int item : array) {
            if (item >= 0) {
                return 0; // Негативний сценарій: елемент не від'ємний
            }
            sum += item;
        }
        return sum;
    }

    // 3. Алгоритм розрахунку N-го елементу послідовності Фібоначчі (F0 = 0, F1 = 1)
    // Повертає -1, якщо індекс N від'ємний
    static long long calculateFibonacci(int n) {
        if (n < 0) {
            return -1; // Негативний сценарій: від'ємний індекс
        }
        if (n == 0) return 0;
        if (n == 1) return 1;

        long long prev = 0;
        long long next = 1;
        for (int i = 2; i <= n; i++) {
            long long sum = prev + next;
            prev = next;
            next = sum;
        }
        return next;
    }

    // 4. Алгоритм розрахунку сили струму на ділянці кола (закон Ома: I = U / R)
    // Повертає -1.0, якщо опір R <= 0
    static double calculateCurrent(double voltage, double resistance) {
        if (resistance <= 0.0) {
            return -1.0; // Негативний сценарій: нульовий або від'ємний опір
        }
        return voltage / resistance;
    }
};

// --- Модульні тести (Unit Tests) ---

void findMinPositive_validArray_p() {
    std::vector<int> testArray = {15, 4, 23, 8, 42};
    assert(AlgorithmHelper::findMinPositive(testArray) == 4);
    std::cout << "[PASS] findMinPositive_validArray_p\n";
}

void findMinPositive_containsNegativeOrEmpty_n() {
    std::vector<int> invalidArray = {10, -5, 3};
    std::vector<int> emptyArray = {};
    assert(AlgorithmHelper::findMinPositive(invalidArray) == -1);
    assert(AlgorithmHelper::findMinPositive(emptyArray) == -1);
    std::cout << "[PASS] findMinPositive_containsNegativeOrEmpty_n\n";
}

void sumNegativeArray_validArray_p() {
    std::vector<int> testArray = {-2, -5, -10, -3};
    assert(AlgorithmHelper::sumNegativeArray(testArray) == -20);
    std::cout << "[PASS] sumNegativeArray_validArray_p\n";
}

void sumNegativeArray_containsPositiveOrEmpty_n() {
    std::vector<int> invalidArray = {-4, 7, -1};
    std::vector<int> emptyArray = {};
    assert(AlgorithmHelper::sumNegativeArray(invalidArray) == 0);
    assert(AlgorithmHelper::sumNegativeArray(emptyArray) == 0);
    std::cout << "[PASS] sumNegativeArray_containsPositiveOrEmpty_n\n";
}

void calculateFibonacci_validIndex_p() {
    assert(AlgorithmHelper::calculateFibonacci(7) == 13);
    assert(AlgorithmHelper::calculateFibonacci(0) == 0);
    std::cout << "[PASS] calculateFibonacci_validIndex_p\n";
}

void calculateFibonacci_negativeIndex_n() {
    assert(AlgorithmHelper::calculateFibonacci(-5) == -1);
    std::cout << "[PASS] calculateFibonacci_negativeIndex_n\n";
}

void calculateCurrent_validValues_p() {
    double result = AlgorithmHelper::calculateCurrent(12.0, 4.0);
    assert(std::abs(result - 3.0) < 0.0001);
    std::cout << "[PASS] calculateCurrent_validValues_p\n";
}

void calculateCurrent_zeroOrNegativeResistance_n() {
    assert(std::abs(AlgorithmHelper::calculateCurrent(12.0, 0.0) - (-1.0)) < 0.0001);
    assert(std::abs(AlgorithmHelper::calculateCurrent(12.0, -2.0) - (-1.0)) < 0.0001);
    std::cout << "[PASS] calculateCurrent_zeroOrNegativeResistance_n\n";
}

int main() {
    findMinPositive_validArray_p();
    findMinPositive_containsNegativeOrEmpty_n();
    sumNegativeArray_validArray_p();
    sumNegativeArray_containsPositiveOrEmpty_n();
    calculateFibonacci_validIndex_p();
    calculateFibonacci_negativeIndex_n();
    calculateCurrent_validValues_p();
    calculateCurrent_zeroOrNegativeResistance_n();

    std::cout << "\nAll 8 unit tests passed successfully!\n";
    return 0;
}
