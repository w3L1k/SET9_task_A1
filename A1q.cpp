#include <bits/stdc++.h>

namespace a1q {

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

    if (!a.empty()) {
        a1q::stringQuickSort(a, 0, static_cast<int>(a.size()) - 1, 0);
    }

    for (const std::string& s : a) {
        std::cout << s << '\n';
    }

    return 0;
}
#endif
