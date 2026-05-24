#include <iostream>
#include <vector>
#include <string>

constexpr int SWITCH_SIZE = 74;

int charAt(const std::string &s, int d) {
    if (d < s.size()) {
        return s[d] + 1;
    }
    return 0;
}

void stringQuickSort(std::vector<std::string> &a, int left, int right, int d) {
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

void radixSort(std::vector<std::string> &a, int left, int right, int d) {
    if (right - left <= 1) {
        return;
    }
    if (right - left < SWITCH_SIZE) {
        stringQuickSort(a, left, right, d);
        return;
    }

    std::vector<int> cnt(257, 0);
    for (int i = left; i < right; ++i) {
        ++cnt[charAt(a[i], d)];
    }

    std::vector<int> pos(257 + 1, 0);
    for (int c = 0; c < 257; ++c) {
        pos[c + 1] = pos[c] + cnt[c];
    }

    std::vector<int> next = pos;
    std::vector<std::string> result(right - left);

    for (int i = left; i < right; ++i) {
        int c = charAt(a[i], d);
        result[next[c]++] = a[i];
    }

    for (int i = left; i < right; ++i) {
        a[i] = result[i - left];
    }

    for (int c = 1; c < 257; ++c) {
        int l = left + pos[c];
        int r = left + pos[c + 1];

        radixSort(a, l, r, d + 1);
    }
}

int main() {
    int n;
    std::cin >> n;

    std::vector<std::string> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    radixSort(a, 0, n, 0);

    for (int i = 0; i < n; ++i) {
        std::cout << a[i] << '\n';
    }

    return 0;
}
