#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <cmath>
#include <algorithm>

using namespace std;
using namespace chrono;

const int N = 100;   // размер массива (константа вместо числа 100 по всему коду)


vector<int> randomArray() {
    mt19937 gen(random_device{}()); // берем системное число рандомное и по mt делаем поток из норм чисел
    uniform_int_distribution<> rool(-99, 99); //rool обращается к объекту и берет число в промежутке
    vector<int> array(N);
    for (int &x : array) {
        x = rool(gen);
    }
    return array;
}

// Ручное создание массива: пользователь вводит N чисел из диапазона [-99, 99]
vector<int> manualArray() {
    vector<int> array(N);
    cout << "Введите " << N << " чисел от -99 до 99 (через пробел или с новой строки):" << endl;

    for (int i = 0; i < N; i++) {
        if (!(cin >> array[i])) {
            if (cin.eof()) return array;
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Это не число, введите элемент " << i << " ещё раз" << endl;
            i--;
        } else if (array[i] < -99 || array[i] > 99) {
            cout << "Число вне диапазона [-99, 99], введите элемент " << i << " ещё раз" << endl;
            i--;
        }
    }
    return array;
}

void printArray(const vector<int>& array) {
    for (const auto& x : array) {
        cout << x << " ";
    }
    cout << "\n";
}


// СОРТИРОВКИ
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    bool swapped; // Флаг для оптимизации
    for (int i = 0; i < n - 1; ++i) {
        swapped = false;

        // Последние i элементов уже на месте
        for (int j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                // Обмен элементов
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }

        // Если обменов не было, массив уже отсортирован
        if (!swapped)
            break;
    }
}

void insertionSort(std::vector<int>& arr) {
    int n = arr.size();
    // Начинаем со второго элемента (индекс 1)
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;

        // Сдвигаем элементы массива, которые больше key,
        // на одну позицию вправо
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        // Вставляем key в правильную позицию
        arr[j + 1] = key;
    }
}

void selectionSort(std::vector<int>& arr) {
    int n = arr.size();
    // Проходим по всем элементам, кроме последнего
    for (int i = 0; i < n - 1; i++) {
        // Находим индекс минимального элемента в оставшейся части
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        // Меняем найденный минимальный элемент с первым элементом неотсортированной части
        if (minIndex != i) {
            swap(arr[i], arr[minIndex]);
        }
    }
}

void gnomeSort(std::vector<int>& arr) {
    int n = arr.size();
    int i = 0;

    while (i < n) {
        // Если мы в начале или текущий элемент больше предыдущего
        if (i == 0 || arr[i] >= arr[i - 1]) {
            i++;  // Двигаемся вперед
        } else {
            // Иначе меняем местами и двигаемся назад
            swap(arr[i], arr[i - 1]);
            i--;
        }
    }
}

void mergeSort(vector<int>& arr) {
    if (arr.size() <= 1) return;   // 0 или 1 элемент уже отсортированы

    int mid = arr.size() / 2;

    // режем массив на две половины (копии)
    vector<int> left(arr.begin(), arr.begin() + mid);
    vector<int> right(arr.begin() + mid, arr.end());

    // сортируем каждую половину
    mergeSort(left);
    mergeSort(right);

    // сливаем две отсортированные половины обратно в arr
    int i = 0, j = 0, k = 0;
    while (i < (int)left.size() && j < (int)right.size()) {
        if (left[i] <= right[j]) arr[k++] = left[i++];
        else arr[k++] = right[j++];
    }
    while (i < (int)left.size()) arr[k++] = left[i++];    // остатки левой
    while (j < (int)right.size()) arr[k++] = right[j++];  // остатки правой
}



//ФУНКЦИЯ MIN MAX (возвращает пару: first = min, second = max)
pair<int, int> findMinMax(const vector<int>& arr) {
    int minElem = arr[0];
    int maxElem = arr[0];

    for (int x : arr) {
        if (x > maxElem) maxElem = x;
        if (x < minElem) minElem = x;
    }
    return {minElem, maxElem};
}

//ФУНКЦИЯ СРЕДНЕГО МЕЖДУ MIN И MAX
int averageMinMax(const vector<int>& arr) {
    int minElem = arr[0];
    int maxElem = arr[0];

    for (int x : arr) {
        if (x > maxElem) maxElem = x;
        if (x < minElem) minElem = x;
    }

    return round((maxElem + minElem) / 2.0);
}


//ПОДСЧЕТ ЭЛЕМЕНТОВ МЕНЬШЕ a И БОЛЬШЕ b
// обе функции возвращают пару: first = сколько меньше a, second = сколько больше b
pair<int, int> linearCount(const vector<int>& arr, int a, int b) {
    int less = 0;
    int greater = 0;

    for (int x : arr) {
        if (x < a) less++;
        if (x > b) greater++;
    }
    return {less, greater};
}

pair<int, int> binaryCount(const vector<int>& arr, int a, int b) {
    int n = arr.size();

    // Граница 1: индекс первого элемента >= a
    int l = 0, r = n;
    while (l < r) {
        int mid = l + (r - l) / 2;
        if (arr[mid] < a) l = mid + 1;
        else r = mid;
    }
    int less = l;                // всё левее строго меньше a

    // Граница 2: индекс первого элемента > b
    l = 0;
    r = n;
    while (l < r) {
        int mid = l + (r - l) / 2;
        if (arr[mid] <= b) l = mid + 1;
        else r = mid;
    }
    int greater = n - l;         // всё начиная отсюда строго больше b

    return {less, greater};
}


// БИНАРНЫЙ ПОИСК (ПРОВЕРКА)
bool binarySearch(const vector<int>& arr, int key) {
    int l = 0;
    int r = arr.size() - 1;

    while (l <= r) {
        int mid = l + (r - l) / 2;

        if (arr[mid] == key) return true;
        if (arr[mid] < key) l = mid + 1;
        else r = mid - 1;
    }
    return false;
}

// ЛИНЕЙНЫЙ ПОИСК (ПРОВЕРКА)
bool linearSearch(const vector<int>& arr, int key) {
    for (int x : arr) {
        if (x == key) return true;
    }
    return false;
}


// ИДЗ (ИНВЕРСИЯ И АНАЛИЗ min max)
void inversionDiff(vector<int>& arr) {
    int before = *max_element(arr.begin(), arr.end()) - *min_element(arr.begin(), arr.end());

    reverse(arr.begin(), arr.end());

    int after = *max_element(arr.begin(), arr.end()) - *min_element(arr.begin(), arr.end());

    cout << "Разность max-min до инверсии: " << before << endl;
    cout << "Разность max-min после инверсии: " << after << endl;
}



//  ПУНКТЫ МЕНЮ (каждый пункт = одна функция)
//  Все пункты работают с текущим массивом base (берут его копию)


// Замер одной сортировки на КОПИИ исходного массива
void measureSort(const string& name, void (*sortFunc)(vector<int>&), const vector<int>& original) {
    vector<int> work = original;   // копия, оригинал не трогаем

    auto t1 = steady_clock::now();
    sortFunc(work);
    auto t2 = steady_clock::now();

    auto time = duration_cast<microseconds>(t2 - t1).count();
    cout << name << ": " << time << " mcs" << endl;
}

// 1. ЗАМЕРЫ СОРТИРОВОК
void taskSorts(const vector<int>& base) {
    vector<int> original = base;   // один массив на все сортировки

    measureSort("Bubble sort", bubbleSort, original);
    measureSort("Insertion sort", insertionSort, original);
    measureSort("Selection sort", selectionSort, original);
    measureSort("Gnome sort", gnomeSort, original);
    measureSort("Merge sort", mergeSort, original);

    cout << "\nВывод: простые сортировки O(n^2), merge sort O(n log n)." << endl;
    cout << "На N = 100 разница небольшая: у merge sort есть лишние расходы (рекурсия и копирование)," << endl;
    cout << "поэтому он не всегда быстрее. Его преимущество видно на больших массивах." << endl;
}


// 2. MIN MAX (неотсортированный и отсортированный массив)
void taskMinMax(const vector<int>& base) {
    vector<int> arr = base;

    // неотсортированный: ищем циклом
    auto t1 = steady_clock::now();
    pair<int, int> res = findMinMax(arr);
    auto t2 = steady_clock::now();
    auto timeUnsorted = duration_cast<nanoseconds>(t2 - t1).count();

    cout << "Неотсортированный массив:" << endl;
    cout << "Минимальный элемент: " << res.first << endl;
    cout << "Максимальный элемент: " << res.second << endl;
    cout << "Время: " << timeUnsorted << " ns" << "\n" << endl;

    insertionSort(arr);

    // отсортированный: берём первый и последний
    t1 = steady_clock::now();
    int minElem = arr[0];
    int maxElem = arr[arr.size() - 1];
    t2 = steady_clock::now();
    auto timeSorted = duration_cast<nanoseconds>(t2 - t1).count();

    cout << "Отсортированный массив:" << endl;
    cout << "Минимальный элемент: " << minElem << endl;
    cout << "Максимальный элемент: " << maxElem << endl;
    cout << "Время: " << timeSorted << " ns" << endl;

    cout << "\nВывод: второе время меньше потому что обращение по индексу это одна операция, а поиск это цикл по всем элементам" << endl;
}


// 3. СРЕДНЕЕ MIN И MAX И ПОИСК СОВПАДЕНИЙ
// (один и тот же код для обоих массивов, поэтому вынесен в функцию)
void averageSearch(const vector<int>& arr) {
    vector<int> indices;   // сюда складываем индексы совпадений, печатаем уже после замера

    auto t1 = steady_clock::now();
    int aver = averageMinMax(arr);
    for (int i = 0; i < (int)arr.size(); i++) {
        if (arr[i] == aver) indices.push_back(i);
    }
    auto t2 = steady_clock::now();
    auto time = duration_cast<microseconds>(t2 - t1).count();

    cout << "Среднее min и max: " << aver << endl;
    cout << "Индексы совпадений: ";
    for (int idx : indices) cout << idx << " ";
    cout << "\nКоличество элементов, равных ариф. среднему min max: " << indices.size() << endl;
    cout << "Выполнено за " << time << " mcs" << "\n" << endl;
}

void taskAverage(const vector<int>& base) {
    vector<int> arr = base;

    cout << "Несортированный массив (индексы совпадений):" << endl;
    averageSearch(arr);

    insertionSort(arr);

    cout << "Сортированный массив (индексы совпадений):" << endl;
    averageSearch(arr);

    cout << "Вывод: количество совпадений одинаковое, а индексы другие (в отсортированном они идут подряд)." << endl;
    cout << "Время почти не отличается: в обоих случаях мы проходим весь массив." << endl;
}


// 4. ПОДСЧЕТ ЭЛЕМЕНТОВ МЕНЬШЕ a И БОЛЬШЕ b (линейно и бинарно)
void taskCount(const vector<int>& base) {
    vector<int> arr = base;
    insertionSort(arr);   // бинарному нужен отсортированный массив

    int a, b;
    cout << "Введите a и b: ";
    cin >> a >> b;
    if (a > b) swap(a, b);

    const int RUNS = 100000;   // повторяем много раз и усредняем, на 100 элементах один замер шумный
    pair<int, int> lin, bin;

    auto t1 = steady_clock::now();
    for (int i = 0; i < RUNS; i++) {
        lin = linearCount(arr, a, b);
    }
    auto t2 = steady_clock::now();
    auto linTime = duration_cast<nanoseconds>(t2 - t1).count() / RUNS;

    t1 = steady_clock::now();
    for (int i = 0; i < RUNS; i++) {
        bin = binaryCount(arr, a, b);
    }
    t2 = steady_clock::now();
    auto binTime = duration_cast<nanoseconds>(t2 - t1).count() / RUNS;

    cout << "Линейный: меньше " << a << " = " << lin.first << ", больше " << b << " = " << lin.second
         << ", в среднем " << linTime << " ns" << endl;
    cout << "Бинарный: меньше " << a << " = " << bin.first << ", больше " << b << " = " << bin.second
         << ", в среднем " << binTime << " ns" << endl;

    cout << "Результаты совпадают: " << (lin == bin ? "да" : "нет") << endl;
    cout << "Вывод: бинарный быстрее, потому что ищет две границы за ~log2(n) шагов вместо прохода по всем n элементам." << endl;
    cout << "Но он работает только на отсортированном массиве." << endl;
}


// 5. БИНАРНЫЙ И ЛИНЕЙНЫЙ ПОИСК ЧИСЛА (среднее по многим прогонам)
void taskSearch(const vector<int>& base) {
    vector<int> arr = base;
    insertionSort(arr);   // бинарному нужен отсортированный массив

    int key;
    cout << "Введите число для поиска (например 1000 для худшего случая): ";
    cin >> key;

    const int RUNS = 100000;   // сколько раз повторяем, чтобы замер не был шумным
    bool foundLin = false;
    bool foundBin = false;

    auto t1 = steady_clock::now();
    for (int i = 0; i < RUNS; i++) {
        foundLin = linearSearch(arr, key);
    }
    auto t2 = steady_clock::now();
    auto linTime = duration_cast<nanoseconds>(t2 - t1).count() / RUNS;   // среднее на 1 поиск

    t1 = steady_clock::now();
    for (int i = 0; i < RUNS; i++) {
        foundBin = binarySearch(arr, key);
    }
    t2 = steady_clock::now();
    auto binTime = duration_cast<nanoseconds>(t2 - t1).count() / RUNS;

    cout << "Линейный поиск: " << (foundLin ? "найдено" : "нет") << ", в среднем " << linTime << " ns" << endl;
    cout << "Бинарный поиск: " << (foundBin ? "найдено" : "нет") << ", в среднем " << binTime << " ns" << endl;

    cout << "Ответы совпадают: " << (foundLin == foundBin ? "да" : "нет") << endl;
    cout << "Вывод: бинарный поиск быстрее (O(log n) против O(n)), но требует отсортированный массив." << endl;
    cout << "Если числа нет, линейный проходит весь массив (худший случай), и разница заметнее." << endl;
}


// 6. ОБМЕН ЭЛЕМЕНТОВ ПО ИНДЕКСАМ
void taskSwap(const vector<int>& base) {
    vector<int> arr = base;

    int i, j;
    cout << "Введите два индекса (от 0 до " << N - 1 << "): ";
    cin >> i >> j;

    // проверка, чтобы не вылететь за границы массива
    if (i < 0 || i >= N || j < 0 || j >= N) {
        cout << "Индекс вне диапазона" << endl;
        return;
    }

    cout << "До обмена:    arr[" << i << "] = " << arr[i] << ", arr[" << j << "] = " << arr[j] << endl;
    swap(arr[i], arr[j]);
    cout << "После обмена: arr[" << i << "] = " << arr[i] << ", arr[" << j << "] = " << arr[j] << endl;

    // обмен очень быстрый, поэтому повторяем много раз и делим на количество
    const int RUNS = 100000;
    auto t1 = steady_clock::now();
    for (int k = 0; k < RUNS; k++) {
        swap(arr[i], arr[j]);
    }
    auto t2 = steady_clock::now();
    auto time = duration_cast<nanoseconds>(t2 - t1).count() / RUNS;
    cout << "Один обмен в среднем: " << time << " ns" << endl;

    cout << "Вывод: обмен это пара присваиваний, он не зависит от размера массива (O(1)) и занимает наносекунды." << endl;
}


// 7. ИДЗ: ИНВЕРСИЯ МАССИВА
void taskIDZ(const vector<int>& base) {
    vector<int> arr = base;

    cout << "Массив до инверсии:" << endl;
    printArray(arr);

    inversionDiff(arr);

    cout << "Массив после инверсии:" << endl;
    printArray(arr);

    cout << "Вывод: разность max-min не изменилась, потому что min и max зависят от набора чисел, а не от порядка." << endl;
    cout << "Инверсия меняет только порядок элементов." << endl;
}


// ====================================================
//  МЕНЮ
// ====================================================

void printMenu() {
    cout << "\n========== МЕНЮ ==========" << endl;
    cout << "1. Замеры сортировок" << endl;
    cout << "2. Поиск min и max" << endl;
    cout << "3. Среднее min и max, поиск совпадений" << endl;
    cout << "4. Подсчёт элементов меньше a и больше b" << endl;
    cout << "5. Бинарный и линейный поиск числа" << endl;
    cout << "6. Обмен элементов по индексам" << endl;
    cout << "7. ИДЗ: инверсия массива" << endl;
    cout << "8. Ввести массив вручную" << endl;
    cout << "9. Новый случайный массив" << endl;
    cout << "10. Показать текущий массив" << endl;
    cout << "0. Выход" << endl;
    cout << "Выбор: ";
}

int main() {
    int choice;
    vector<int> base = randomArray();   // текущий массив, с ним работают все пункты меню

    do {
        printMenu();

        // если ввели не число (буквы и т.п.), сбрасываем ввод, иначе программа зациклится
        if (!(cin >> choice)) {
            if (cin.eof()) return 0;
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
        }
        cout << endl;

        switch (choice) {
            case 1: taskSorts(base);   break;
            case 2: taskMinMax(base);  break;
            case 3: taskAverage(base); break;
            case 4: taskCount(base);   break;
            case 5: taskSearch(base);  break;
            case 6: taskSwap(base);    break;
            case 7: taskIDZ(base);     break;
            case 8: base = manualArray(); cout << "Массив создан" << endl; break;
            case 9: base = randomArray(); cout << "Создан новый случайный массив" << endl; break;
            case 10: printArray(base); break;
            case 0: cout << "Выход" << endl; break;
            default: cout << "Нет такого пункта, попробуй ещё раз" << endl;
        }
    } while (choice != 0);

    return 0;
}