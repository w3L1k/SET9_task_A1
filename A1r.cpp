#include <bits/stdc++.h>

namespace a1r {

int charAt(const std::string& s, int index) {
    if (index >= static_cast<int>(s.size())) {
        return -1;
    }
    return static_cast<unsigned char>(s[index]);
}

void msdRadixSort(std::vector<std::string>& a, std::vector<std::string>& buffer,
                  int left, int right, int depth) {
    if (right - left <= 1) {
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
        msdRadixSort(a, buffer, bucketLeft, bucketRight, depth + 1);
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
    a1r::msdRadixSort(a, buffer, 0, n, 0);

    for (const std::string& s : a) {
        std::cout << s << '\n';
    }

    return 0;
}
#endif
