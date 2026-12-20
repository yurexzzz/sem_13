// Задание 2. Сортировка выбором для массива и для связного списка.
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <random>
#include <vector>
using namespace std;

struct Node {
    int value;
    Node* next;
};

long long comparisons = 0;

void sortArray(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (a[j] < a[min]) min = j;
        }
        swap(a[i], a[min]);
    }
}

// Вместо индексов i, j, min используются указатели.
void sortList(Node* top) {
    for (Node* i = top; i != nullptr; i = i->next) {
        Node* min = i;
        for (Node* j = i->next; j != nullptr; j = j->next) {
            comparisons++;
            if (j->value < min->value) min = j;
        }
        swap(i->value, min->value);
    }
}

Node* makeList(const vector<int>& a) {
    Node* top = nullptr;
    for (int i = (int)a.size() - 1; i >= 0; i--) top = new Node{a[i], top};
    return top;
}

void deleteList(Node* top) {
    while (top != nullptr) {
        Node* next = top->next;
        delete top;
        top = next;
    }
}

bool equal(Node* top, const vector<int>& a) {
    for (int x : a) {
        if (top == nullptr || top->value != x) return false;
        top = top->next;
    }
    return top == nullptr;
}

int main() {
    mt19937 gen(13);
    printf("%6s %12s %12s %12s %10s %10s\n", "n", "n(n-1)/2", "array",
           "list", "array,ms", "list,ms");
    for (int n : {0, 1, 10, 1000, 2000, 4000, 8000, 16000}) {
        vector<int> a(n);
        for (int& x : a) x = gen() % 100000;
        vector<int> right = a;
        sort(right.begin(), right.end());
        Node* top = makeList(a);

        comparisons = 0;
        auto t0 = chrono::steady_clock::now();
        sortArray(a);
        auto t1 = chrono::steady_clock::now();
        long long c1 = comparisons;
        comparisons = 0;
        auto t2 = chrono::steady_clock::now();
        sortList(top);
        auto t3 = chrono::steady_clock::now();

        if (a != right || !equal(top, right)) {
            printf("Ошибка сортировки\n");
            return 1;
        }
        chrono::duration<double, milli> ta = t1 - t0, tl = t3 - t2;
        printf("%6d %12lld %12lld %12lld %10.2f %10.2f\n", n,
               (long long)n * (n - 1) / 2, c1, comparisons, ta.count(),
               tl.count());
        deleteList(top);
    }
    return 0;
}
