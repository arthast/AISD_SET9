#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

int lcpCompare(const std::string &a, const std::string &b) {
    size_t lcp = 0;
    size_t mn = std::min(a.size(), b.size());

    while (lcp < mn && a[lcp] == b[lcp]) {
        ++lcp;
    }

    if (lcp == a.size() && lcp == b.size()) {
        return 0;
    }
    if (lcp == a.size()) {
        return -1;
    }
    if (lcp == b.size()) {
        return 1;
    }

    unsigned char ca = static_cast<unsigned char>(a[lcp]);
    unsigned char cb = static_cast<unsigned char>(b[lcp]);

    if (a[lcp] < b[lcp]) {
        return -1;
    }
    return 1;
}

void merge(std::vector<std::string> &a, int left, int mid, int right) {
    std::vector<std::string> result;
    int i = left;
    int j = mid;

    while (i < mid && j < right) {
        if (lcpCompare(a[i], a[j]) <= 0) {
            result.push_back(a[i++]);
        } else {
            result.push_back(a[j++]);
        }
    }

    while (i < mid) {
        result.push_back(a[i++]);
    }
    while (j < right) {
        result.push_back(a[j++]);
    }

    for (i = left; i < right; ++i) {
        a[i] = result[i - left];
    }
}

void mergeSort(std::vector<std::string> &a, int left, int right) {
    if (right - left <= 1) {
        return;
    }

    int mid = (left + right) / 2;
    mergeSort(a, left, mid);
    mergeSort(a, mid, right);
    merge(a, left, mid, right);
}

int main() {
    int n;
    std::cin >> n;

    std::vector<std::string> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    mergeSort(a, 0, n);

    for (int i = 0; i < n; ++i) {
        std::cout << a[i] << '\n';
    }

    return 0;
}
