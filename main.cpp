#include <iostream>
#include <random>
#include <chrono>
#include <cmath>
using namespace std;
using namespace chrono;

const int N = 100;
int a[N];
int s[N];
int orig[N];

void quickSort(int* arr, int l, int r) {
    if (l >= r) return;
    int pivot = arr[l + (r - l) / 2];
    int i = l, j = r;
    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) {
            swap(arr[i], arr[j]);
            i++;
            j--;
        }
    }
    quickSort(arr, l, j);
    quickSort(arr, i, r);
}

void printArray(const int* arr, int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
        if ((i + 1) % 10 == 0) cout << "\n";
    }
    cout << "\n";
}

int main() {
    mt19937 gen(random_device{}());
    uniform_int_distribution<> d(-99, 99);

    int again = 1;
    while (again == 1) {
        cout << "\n1) СОЗДАЙ МАССИВ \n";
        int mode = 0;
        while (mode != 1 && mode != 2) {
            cout << " ВВЕДИТЕ 1 - СЛУЧАЙНО (от -99 до 99), 2 - ВРУЧНУЮ(сам хочешь потыкать от -99 до 99): ";
            cin >> mode;
        }
        if (mode == 1) {
            for (int i = 0; i < N; i++) a[i] = d(gen);
        } else {
            cout << "ВВЕДИТЕ " << N << " ЦЕЛЫХ ЧИСЕЛ ЧЕРЕЗ ПРОБЕЛ : ";
            for (int i = 0; i < N; i++) cin >> a[i];
        }
        for (int i = 0; i < N; i++) orig[i] = a[i];
        cout << "\nВаш массив:\n";
        printArray(a, N);

        cout << "\n2) СОРТИРОВКИ (вставки, шейкером, гномья , выбором и быстрая) \n";
        int t[N];

        for (int i = 0; i < N; i++) t[i] = a[i];
        auto t1 = steady_clock::now();
        for (int i = 1; i < N; i++) {
            int key = t[i];
            int j = i - 1;
            while (j >= 0 && t[j] > key) {
                t[j + 1] = t[j];
                j--;
            }
            t[j + 1] = key;
        }
        auto t2 = steady_clock::now();
        cout << "Сортировка вставками: " << duration_cast<microseconds>(t2 - t1).count() << " мкс\n";

        for (int i = 0; i < N; i++) t[i] = a[i];
        t1 = steady_clock::now();
        int left = 0, right = N - 1;
        bool swapped = true;
        while (swapped) {
            swapped = false;
            for (int i = left; i < right; i++) {
                if (t[i] > t[i + 1]) {
                    swap(t[i], t[i + 1]);
                    swapped = true;
                }
            }
            right--;
            for (int i = right; i > left; i--) {
                if (t[i - 1] > t[i]) {
                    swap(t[i - 1], t[i]);
                    swapped = true;
                }
            }
            left++;
        }
        t2 = steady_clock::now();
        cout << "Шейкерная сортировка: " << duration_cast<microseconds>(t2 - t1).count() << " мкс\n";

        for (int i = 0; i < N; i++) t[i] = a[i];
        t1 = steady_clock::now();
        int g = 0;
        while (g < N) {
            if (g == 0 || t[g] >= t[g - 1]) g++;
            else {
                swap(t[g], t[g - 1]);
                g--;
            }
        }
        t2 = steady_clock::now();
        cout << "Гномья сортировка:    " << duration_cast<microseconds>(t2 - t1).count() << " мкс\n";

        for (int i = 0; i < N; i++) t[i] = a[i];
        t1 = steady_clock::now();
        for (int i = 0; i < N - 1; i++) {
            int minIdx = i;
            for (int j = i + 1; j < N; j++)
                if (t[j] < t[minIdx]) minIdx = j;
            if (minIdx != i) swap(t[i], t[minIdx]);
        }
        t2 = steady_clock::now();
        cout << "Сортировка выбором:   " << duration_cast<microseconds>(t2 - t1).count() << " мкс\n";

        for (int i = 0; i < N; i++) t[i] = a[i];
        t1 = steady_clock::now();
        quickSort(t, 0, N - 1);
        t2 = steady_clock::now();
        cout << "Быстрая сортировка:   " << duration_cast<microseconds>(t2 - t1).count() << " мкс\n";

        for (int i = 0; i < N; i++) s[i] = t[i];
        cout << "\nОтсортированный массив:\n";
        printArray(s, N);

        cout << "\n3) МАКСИМУМ И МИНИМУМ \n";
        const int REP = 1000;
        volatile int mx = 0, mn = 0;

        t1 = steady_clock::now();
        for (int r = 0; r < REP; r++) {
            int tmax = a[0], tmin = a[0];
            for (int i = 1; i < N; i++) {
                if (a[i] > tmax) tmax = a[i];
                if (a[i] < tmin) tmin = a[i];
            }
            mx = tmax;
            mn = tmin;
        }
        t2 = steady_clock::now();
        cout << "Неотсортированный массив: максимум = " << mx << ", минимум = " << mn
             << ", время поиска = " << duration_cast<nanoseconds>(t2 - t1).count() / REP << " нс\n";

        t1 = steady_clock::now();
        for (int r = 0; r < REP; r++) {
            mx = s[N - 1];
            mn = s[0];
        }
        t2 = steady_clock::now();
        cout << "Отсортированный массив:   максимум = " << mx << ", минимум = " << mn
             << ", время поиска = " << duration_cast<nanoseconds>(t2 - t1).count() / REP << " нс\n";

        cout << "\n4) СРЕДНЕЕ МАКСИМУМА И МИНИМУМА \n";
        int avg = (int)round((s[N - 1] + s[0]) / 2.0);
        cout << "Среднее значение = " << avg << "\n";

        t1 = steady_clock::now();
        int count = 0;
        cout << "Индексы в неотсортированном массиве: ";
        for (int i = 0; i < N; i++) {
            if (a[i] == avg) {
                cout << i << " ";
                count++;
            }
        }
        t2 = steady_clock::now();
        if (count == 0) cout << "таких элементов нет";
        cout << "\nКоличество в неотсортированном массиве: " << count << "\n";
        cout << "Время поиска в неотсортированном массиве: " << duration_cast<microseconds>(t2 - t1).count() << " мкс\n";

        t1 = steady_clock::now();
        count = 0;
        cout << "\nИндексы в отсортированном массиве: ";
        for (int i = 0; i < N; i++) {
            if (s[i] == avg) {
                cout << i << " ";
                count++;
            }
        }
        t2 = steady_clock::now();
        if (count == 0) cout << "таких элементов нет";
        cout << "\nКоличество в отсортированном массиве: " << count << "\n";
        cout << "Время поиска в отсортированном массиве: " << duration_cast<microseconds>(t2 - t1).count() << " мкс\n";

        cout << "\n5) ЭЛЕМЕНТЫ МЕНЬШЕ ЧИСЛА a \n";
        int x;
        cout << "Введите число a: ";
        cin >> x;
        count = 0;
        while (count < N && s[count] < x) count++;
        cout << "Элементов, меньших " << x << ": " << count << "\n";

        cout << "\n6) ЭЛЕМЕНТЫ БОЛЬШЕ ЧИСЛА b \n";
        cout << "Введите число b: ";
        cin >> x;
        count = 0;
        for (int i = N - 1; i >= 0 && s[i] > x; i--) count++;
        cout << "Элементов, больших " << x << ": " << count << "\n";

        cout << "\n7) БИНАРНЫЙ ПОИСК И ПЕРЕБОР \n";
        cout << "Введите число, которое хотите найти в массиве: ";
        cin >> x;
        volatile int res = 0;

        t1 = steady_clock::now();
        for (int r = 0; r < REP; r++) {
            int l = 0, h = N - 1, found = -1;
            while (l <= h) {
                int mid = l + (h - l) / 2;
                if (s[mid] == x) {
                    found = mid;
                    break;
                }
                if (s[mid] < x) l = mid + 1;
                else h = mid - 1;
            }
            res = found;
        }
        t2 = steady_clock::now();
        cout << "Бинарный поиск: " << (res != -1 ? "число найдено" : "числа нет в массиве")
             << ", время = " << duration_cast<nanoseconds>(t2 - t1).count() / REP << " нс\n";

        t1 = steady_clock::now();
        for (int r = 0; r < REP; r++) {
            int found = -1;
            for (int i = 0; i < N; i++) {
                if (a[i] == x) {
                    found = i;
                    break;
                }
            }
            res = found;
        }
        t2 = steady_clock::now();
        cout << "Перебор:        " << (res != -1 ? "число найдено" : "числа нет в массиве")
             << ", время = " << duration_cast<nanoseconds>(t2 - t1).count() / REP << " нс\n";

        cout << "\n ОБМЕН ДВУХ ЭЛЕМЕНТОВ \n";
        int i1 = -1, i2 = -1;
        while (i1 < 0 || i1 >= N) {
            cout << "Введите индекс первого элемента (от 0 до " << N - 1 << "): ";
            cin >> i1;
        }
        while (i2 < 0 || i2 >= N) {
            cout << "Введите индекс второго элемента (от 0 до " << N - 1 << "): ";
            cin >> i2;
        }
        t1 = steady_clock::now();
        for (int r = 0; r < REP; r++) swap(a[i1], a[i2]);
        t2 = steady_clock::now();
        cout << "Время одного обмена: " << duration_cast<nanoseconds>(t2 - t1).count() / REP << " нс\n";
        swap(a[i1], a[i2]);
        cout << "Массив после обмена:\n";
        printArray(a, N);

        cout << "\n ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ НОМЕР 7: ИНВЕРСИЯ МАССИВА \n";
        cout << "Исходный массив:\n";
        printArray(orig, N);
        int omax = orig[0], omin = orig[0];
        for (int i = 1; i < N; i++) {
            if (orig[i] > omax) omax = orig[i];
            if (orig[i] < omin) omin = orig[i];
        }
        cout << "До инверсии: максимум - минимум = " << omax - omin << "\n";

        for (int i = 0; i < N / 2; i++) swap(orig[i], orig[N - 1 - i]);

        int imax = orig[0], imin = orig[0];
        for (int i = 1; i < N; i++) {
            if (orig[i] > imax) imax = orig[i];
            if (orig[i] < imin) imin = orig[i];
        }
        cout << "\nМассив после инверсии:\n";
        printArray(orig, N);
        cout << "После инверсии: максимум - минимум = " << imax - imin << "\n";

        cout << "\nХОТИТЕ НАЧАТЬ ЗАНОВО? ВВЕДИТЕ 1 - ДА, 0 -  НЕТ: ";
        cin >> again;
    }
    return 0;
}
