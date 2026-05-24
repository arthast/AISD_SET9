#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

const int MIN_LEN = 10;
const int MAX_LEN = 200;
const int MIN_SIZE = 100;
const int MAX_SIZE = 3000;
const int STEP = 100;
const int RUNS = 5;
const int ALPHABET = 257;
const int SWITCH_SIZE = 74;

long long cmpCnt = 0;

class StringGenerator {
private:
    std::mt19937 rng;
    std::string alphabet;

public:
    StringGenerator() : rng(12345),
                        alphabet("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#%:;^&*()-") {
    }

    std::string randomString() {
        std::uniform_int_distribution<int> lenDist(MIN_LEN, MAX_LEN);
        std::uniform_int_distribution<int> charDist(0, (int)alphabet.size() - 1);

        int len = lenDist(rng);
        std::string s;
        for (int i = 0; i < len; ++i) {
            s += alphabet[charDist(rng)];
        }
        return s;
    }

    std::vector<std::string> randomArray(int n) {
        std::vector<std::string> a(n);
        for (int i = 0; i < n; ++i) {
            a[i] = randomString();
        }
        return a;
    }

    std::vector<std::string> reversedArray(int n) {
        std::vector<std::string> a = randomArray(n);
        std::sort(a.begin(), a.end(), std::greater<std::string>());
        return a;
    }

    std::vector<std::string> nearlySortedArray(int n) {
        std::vector<std::string> a = randomArray(n);
        std::sort(a.begin(), a.end());

        std::uniform_int_distribution<int> indexDist(0, n - 1);
        for (int i = 0; i < std::max(1, n / 50); ++i) {
            std::swap(a[indexDist(rng)], a[indexDist(rng)]);
        }
        return a;
    }

    std::vector<std::string> subarray(const std::vector<std::string>& a, int n) {
        return std::vector<std::string>(a.begin(), a.begin() + n);
    }
};

int charAt(const std::string& s, int d) {
    if (d < s.size()) {
        return s[d] + 1;
    }
    return 0;
}

int compareStrings(const std::string& a, const std::string& b) {
    int len = std::min(a.size(), b.size());

    for (int i = 0; i < len; ++i) {
        ++cmpCnt;
        if (a[i] < b[i]) {
            return -1;
        }
        if (a[i] > b[i]) {
            return 1;
        }
    }

    if (a.size() < b.size()) {
        return -1;
    }
    if (a.size() > b.size()) {
        return 1;
    }
    return 0;
}

int lcpCompare(const std::string& a, const std::string& b) {
    int lcp = 0;
    int len = std::min(a.size(), b.size());

    while (lcp < len) {
        ++cmpCnt;
        if (a[lcp] < b[lcp]) {
            return -1;
        }
        if (a[lcp] > b[lcp]) {
            return 1;
        }
        ++lcp;
    }

    if (a.size() < b.size()) {
        return -1;
    }
    if (a.size() > b.size()) {
        return 1;
    }
    return 0;
}

int charCompare(int a, int b) {
    ++cmpCnt;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void quickSort(std::vector<std::string>& a, int left, int right) {
    if (right - left <= 1) {
        return;
    }

    std::string pivot = a[(left + right) / 2];
    int i = left;
    int j = right - 1;

    while (i <= j) {
        while (compareStrings(a[i], pivot) < 0) {
            ++i;
        }
        while (compareStrings(a[j], pivot) > 0) {
            --j;
        }
        if (i <= j) {
            std::swap(a[i++], a[j--]);
        }
    }

    quickSort(a, left, j + 1);
    quickSort(a, i, right);
}

void merge(std::vector<std::string>& a, int left, int mid, int right, bool lcp) {
    std::vector<std::string> result;
    int i = left;
    int j = mid;

    while (i < mid && j < right) {
        int cmp = lcp ? lcpCompare(a[i], a[j]) : compareStrings(a[i], a[j]);
        if (cmp <= 0) {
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

void mergeSort(std::vector<std::string>& a, int left, int right, bool lcp = false) {
    if (right - left <= 1) {
        return;
    }

    int mid = (left + right) / 2;
    mergeSort(a, left, mid, lcp);
    mergeSort(a, mid, right, lcp);
    merge(a, left, mid, right, lcp);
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
        int cmp = charCompare(charAt(a[i], d), pivot);

        if (cmp < 0) {
            std::swap(a[lt++], a[i++]);
        } else if (cmp > 0) {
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

void radixSort(std::vector<std::string>& a, int left, int right, int d, bool useQuick) {
    if (right - left <= 1) {
        return;
    }
    if (useQuick && right - left < SWITCH_SIZE) {
        stringQuickSort(a, left, right, d);
        return;
    }

    std::vector<int> cnt(ALPHABET, 0);
    for (int i = left; i < right; ++i) {
        ++cnt[charAt(a[i], d)];
    }

    std::vector<int> pos(ALPHABET + 1, 0);
    for (int c = 0; c < ALPHABET; ++c) {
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

    for (int c = 1; c < ALPHABET; ++c) {
        radixSort(a, left + pos[c], left + pos[c + 1], d + 1, useQuick);
    }
}

void runQuickSort(std::vector<std::string>& a) {
    quickSort(a, 0, a.size());
}

void runMergeSort(std::vector<std::string>& a) {
    mergeSort(a, 0, a.size());
}

void runLcpMergeSort(std::vector<std::string>& a) {
    mergeSort(a, 0, a.size(), true);
}

void runStringQuickSort(std::vector<std::string>& a) {
    stringQuickSort(a, 0, a.size(), 0);
}

void runRadixSort(std::vector<std::string>& a) {
    radixSort(a, 0, a.size(), 0, false);
}

void runRadixQuickSort(std::vector<std::string>& a) {
    radixSort(a, 0, a.size(), 0, true);
}

struct Result {
    long long time;
    long long comparisons;
};

typedef void (*SortFunction)(std::vector<std::string>&);

class StringSortTester {
private:
    int runs;

    long long median(std::vector<long long> a) {
        std::sort(a.begin(), a.end());
        return a[a.size() / 2];
    }

public:
    StringSortTester(int runs = RUNS) : runs(runs) {
    }

    Result measure(const std::vector<std::string>& a, SortFunction sort) {
        std::vector<long long> times;
        std::vector<long long> comparisons;

        for (int i = 0; i < runs; ++i) {
            std::vector<std::string> b = a;
            cmpCnt = 0;

            auto start = std::chrono::high_resolution_clock::now();
            sort(b);
            auto finish = std::chrono::high_resolution_clock::now();

            times.push_back(std::chrono::duration_cast<std::chrono::microseconds>(finish - start).count());
            comparisons.push_back(cmpCnt);
        }

        return {median(times), median(comparisons)};
    }
};

struct Algorithm {
    std::string name;
    SortFunction sort;
};

int main() {
    StringGenerator generator;
    StringSortTester tester;

    std::vector<std::string> random = generator.randomArray(MAX_SIZE);
    std::vector<std::string> reversed = generator.reversedArray(MAX_SIZE);
    std::vector<std::string> nearly = generator.nearlySortedArray(MAX_SIZE);

    std::vector<std::string> dataNames = {"random", "reversed", "nearly_sorted"};
    std::vector<std::vector<std::string> > data = {random, reversed, nearly};
    std::vector<Algorithm> algorithms = {
        {"quick_sort", runQuickSort},
        {"merge_sort", runMergeSort},
        {"string_quick_sort", runStringQuickSort},
        {"lcp_merge_sort", runLcpMergeSort},
        {"radix_sort", runRadixSort},
        {"radix_quick_sort", runRadixQuickSort}
    };

    std::ofstream out("results.csv");
    out << "data,size,algorithm,time_microseconds,char_comparisons\n";

    for (int t = 0; t < (int)data.size(); ++t) {
        for (int n = MIN_SIZE; n <= MAX_SIZE; n += STEP) {
            std::vector<std::string> a = generator.subarray(data[t], n);

            for (Algorithm algorithm: algorithms) {
                Result result = tester.measure(a, algorithm.sort);
                out << dataNames[t] << ','
                    << n << ','
                    << algorithm.name << ','
                    << result.time << ','
                    << result.comparisons << '\n';
            }
        }
    }

    return 0;
}
