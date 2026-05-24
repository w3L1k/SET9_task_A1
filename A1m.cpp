#include <bits/stdc++.h>

namespace a1m {

int lcpCompare(const std::string& first, const std::string& second, int knownLcp,
               long long* charComparisons = nullptr) {
    int i = knownLcp;
    int firstSize = static_cast<int>(first.size());
    int secondSize = static_cast<int>(second.size());

    while (i < firstSize && i < secondSize) {
        if (charComparisons != nullptr) {
            ++(*charComparisons);
        }
        if (first[i] != second[i]) {
            break;
        }
        ++i;
    }

    if (i == firstSize && i == secondSize) {
        return 0;
    }
    if (i == firstSize) {
        return -1;
    }
    if (i == secondSize) {
        return 1;
    }
    return static_cast<unsigned char>(first[i]) < static_cast<unsigned char>(second[i]) ? -1 : 1;
}

void stringMergeSort(std::vector<std::string>& a, std::vector<std::string>& buffer,
                     int left, int right, int depth, long long* charComparisons = nullptr) {
    if (right - left <= 1) {
        return;
    }

    int middle = left + (right - left) / 2;
    stringMergeSort(a, buffer, left, middle, depth, charComparisons);
    stringMergeSort(a, buffer, middle, right, depth, charComparisons);

    int i = left;
    int j = middle;
    int k = left;

    while (i < middle && j < right) {
        if (lcpCompare(a[i], a[j], depth, charComparisons) <= 0) {
            buffer[k] = a[i];
            ++i;
        } else {
            buffer[k] = a[j];
            ++j;
        }
        ++k;
    }

    while (i < middle) {
        buffer[k] = a[i];
        ++i;
        ++k;
    }

    while (j < right) {
        buffer[k] = a[j];
        ++j;
        ++k;
    }

    for (int index = left; index < right; ++index) {
        a[index] = buffer[index];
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
    a1m::stringMergeSort(a, buffer, 0, n, 0);

    for (const std::string& s : a) {
        std::cout << s << '\n';
    }

    return 0;
}
#endif
