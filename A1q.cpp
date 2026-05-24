#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>

int charAt(const std::string& s, int d) {
    if (d < s.size()) {
        return s[d] + 1;
    }
    return 0;
}

void stringQuickSort(std::vector<std::string>& a, int left, int right, int d) {
    if (right - left <= 1) {
        return;
    }

    int mid = (left + right) / 2;
    std::swap(a[left], a[mid]);

    int lt = left;
    int gt = right - 1;
    int i = left + 1;
    int pivot = charAt(a[left], d);

    while (i <= gt) {
        int cur = charAt(a[i], d);

        if (cur < pivot) {
            std::swap(a[lt++], a[i++]);
        } else if (cur > pivot) {
            std::swap(a[i], a[gt--]);
        } else {
            ++i;
        }
    }

    stringQuickSort(a, left, lt, d);
    if (pivot > 0) {
        stringQuickSort(a, lt, gt + 1, d + 1);
    }
    stringQuickSort(a, gt + 1, right, d);
}

int main() {
    int n;
    std::cin >> n;

    std::vector<std::string> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    stringQuickSort(a, 0, n, 0);

    for (int i = 0; i < n; ++i) {
        std::cout << a[i] << '\n';
    }

    return 0;
}
