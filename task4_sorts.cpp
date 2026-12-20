// Задание 4. Четыре сортировки: буквы EXAMPLE, эффективность, устойчивость.
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <random>
#include <string>
#include <vector>
using namespace std;

// index - место в исходном массиве, по нему проверяется устойчивость.
struct Item {
    int key;
    int index;
};

long long comparisons = 0;
bool showSteps = false;

bool less_(const Item& a, const Item& b) {
    comparisons++;
    return a.key < b.key;
}

// Печать букв; у повторяющейся E показан её номер.
void print(const vector<Item>& a) {
    if (!showSteps) return;
    for (const Item& x : a) {
        if (x.key == 'E') printf(" E%d", x.index == 0 ? 1 : 2);
        else printf(" %c ", x.key);
    }
    printf("\n");
}

void selectionSort(vector<Item>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++)
            if (less_(a[j], a[min])) min = j;
        swap(a[i], a[min]);
        print(a);
    }
}

// Если за проход не было обменов, массив уже отсортирован.
void bubbleSort(vector<Item>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (less_(a[j + 1], a[j])) {
                swap(a[j], a[j + 1]);
                swapped = true;
            }
        }
        print(a);
        if (!swapped) break;
    }
}

void mergeSort(vector<Item>& a, int left, int right) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    mergeSort(a, left, mid);
    mergeSort(a, mid + 1, right);
    vector<Item> b;
    int i = left, j = mid + 1;
    while (i <= mid && j <= right) {
        // При равных ключах берём элемент из левой части.
        if (less_(a[j], a[i])) b.push_back(a[j++]);
        else b.push_back(a[i++]);
    }
    while (i <= mid) b.push_back(a[i++]);
    while (j <= right) b.push_back(a[j++]);
    for (int k = 0; k < (int)b.size(); k++) a[left + k] = b[k];
    print(a);
}

// Опорный элемент - первый, разбиение двумя встречными указателями.
void quickSort(vector<Item>& a, int left, int right) {
    if (left >= right) return;
    Item pivot = a[left];
    int i = left, j = right + 1;
    while (true) {
        do i++; while (i <= right && less_(a[i], pivot));
        do j--; while (less_(pivot, a[j]));
        if (i >= j) break;
        swap(a[i], a[j]);
    }
    swap(a[left], a[j]);
    print(a);
    quickSort(a, left, j - 1);
    quickSort(a, j + 1, right);
}

void runSort(int number, vector<Item>& a) {
    if (number == 0) selectionSort(a);
    if (number == 1) bubbleSort(a);
    if (number == 2) mergeSort(a, 0, (int)a.size() - 1);
    if (number == 3) quickSort(a, 0, (int)a.size() - 1);
}

bool sorted(const vector<Item>& a) {
    for (int i = 1; i < (int)a.size(); i++)
        if (a[i].key < a[i - 1].key) return false;
    return true;
}

bool stable(const vector<Item>& a) {
    for (int i = 1; i < (int)a.size(); i++)
        if (a[i].key == a[i - 1].key && a[i].index < a[i - 1].index)
            return false;
    return true;
}

int main() {
    const char* names[] = {"selection", "bubble", "merge", "quick"};
    mt19937 gen(4);

    printf("1. EXAMPLE\n");
    for (int s = 0; s < 4; s++) {
        string word = "EXAMPLE";
        vector<Item> a;
        for (int i = 0; i < 7; i++) a.push_back({word[i], i});
        showSteps = true;
        printf("%s:\n", names[s]);
        print(a);
        comparisons = 0;
        runSort(s, a);
        printf(" сравнений: %lld, порядок E1, E2 %s\n", comparisons,
               stable(a) ? "сохранён" : "нарушен");
    }
    showSteps = false;

    printf("\n2. Эффективность: сравнения и время, мс\n");
    // 0 - случайный массив, 1 - уже отсортированный
    for (int type = 0; type < 2; type++) {
        printf("%s\n", type == 0 ? "случайный массив" : "отсортированный");
        printf("%6s", "n");
        for (const char* name : names) printf(" %11s %8s", name, "ms");
        printf("\n");
        for (int n : {1000, 2000, 4000, 8000, 16000}) {
            vector<Item> data(n);
            for (int i = 0; i < n; i++)
                data[i] = {type == 0 ? (int)(gen() % 1000000) : i, i};
            printf("%6d", n);
            for (int s = 0; s < 4; s++) {
                vector<Item> a = data;
                comparisons = 0;
                auto start = chrono::steady_clock::now();
                runSort(s, a);
                chrono::duration<double, milli> t =
                    chrono::steady_clock::now() - start;
                if (!sorted(a)) return 1;
                printf(" %11lld %8.2f", comparisons, t.count());
            }
            printf("\n");
        }
    }

    printf("\n3. Устойчивость: 1000 массивов по 50 элементов, ключи 0..9\n");
    for (int s = 0; s < 4; s++) {
        int broken = 0;
        for (int test = 0; test < 1000; test++) {
            vector<Item> a(50);
            for (int i = 0; i < 50; i++) a[i] = {(int)(gen() % 10), i};
            runSort(s, a);
            if (!sorted(a)) return 1;
            if (!stable(a)) broken++;
        }
        printf("%-10s порядок нарушен в %d массивах\n", names[s], broken);
    }
    return 0;
}
