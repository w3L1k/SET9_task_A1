#include <bits/stdc++.h>

namespace a1rq {

int charAt(const std::string& s, int index) {
    if (index >= static_cast<int>(s.size())) {
        return -1;
    }
    return static_cast<unsigned char>(s[index]);
}

void stringQuickSort(std::vector<std::string>& a, int left, int right, int depth,
                     long long* charComparisons = nullptr) {
    if (left >= right) {
        return;
    }

    int less = left;
    int greater = right;
    int pivot = charAt(a[left + (right - left) / 2], depth);
    int i = left;

    while (i <= greater) {
        int current = charAt(a[i], depth);
        if (charComparisons != nullptr && current != -1 && pivot != -1) {
            ++(*charComparisons);
        }
        if (current < pivot) {
            std::swap(a[less], a[i]);
            ++less;
            ++i;
        } else if (current > pivot) {
            std::swap(a[i], a[greater]);
            --greater;
        } else {
            ++i;
        }
    }

    stringQuickSort(a, left, less - 1, depth, charComparisons);
    if (pivot >= 0) {
        stringQuickSort(a, less, greater, depth + 1, charComparisons);
    }
    stringQuickSort(a, greater + 1, right, depth, charComparisons);
}

void msdRadixQuickSort(std::vector<std::string>& a, std::vector<std::string>& buffer,
                       int left, int right, int depth, long long* charComparisons = nullptr) {
    constexpr int switchLimit = 74;
    if (right - left <= 1) {
        return;
    }
    if (right - left < switchLimit) {
        stringQuickSort(a, left, right - 1, depth, charComparisons);
        return;
    }

    constexpr int alphabetSize = 256;
    constexpr int shift = 1;
    std::vector<int> count(alphabetSize + 2, 0);

    for (int i = left; i < right; ++i) {
        int c = charAt(a[i], depth);
        ++count[c + shift + 1];
    }

    for (int i = 1; i < static_cast<int>(count.size()); ++i) {
        count[i] += count[i - 1];
    }

    std::vector<int> starts = count;

    for (int i = left; i < right; ++i) {
        int c = charAt(a[i], depth);
        buffer[left + count[c + shift]++] = a[i];
    }

    for (int i = left; i < right; ++i) {
        a[i] = buffer[i];
    }

    for (int c = 0; c < alphabetSize; ++c) {
        int bucketLeft = left + starts[c + shift];
        int bucketRight = left + starts[c + shift + 1];
        msdRadixQuickSort(a, buffer, bucketLeft, bucketRight, depth + 1, charComparisons);
    }
}

}

#ifndef A1_NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    std::vector<std::string> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    std::vector<std::string> buffer(n);
    a1rq::msdRadixQuickSort(a, buffer, 0, n, 0);

    for (const std::string& s : a) {
        std::cout << s << '\n';
    }

    return 0;
}
#endif
