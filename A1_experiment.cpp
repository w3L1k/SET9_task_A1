#include <bits/stdc++.h>

#define A1_NO_MAIN
#include "A1m.cpp"
#include "A1q.cpp"
#include "A1r.cpp"
#include "A1rq.cpp"
#undef A1_NO_MAIN

class StringGenerator {
public:
    StringGenerator() : randomEngine(42) {
    }

    std::vector<std::string> randomArray(int size) {
        std::vector<std::string> result;
        result.reserve(size);
        for (int i = 0; i < size; ++i) {
            result.push_back(randomString());
        }
        return result;
    }

    std::vector<std::string> reversedArray(int size) {
        std::vector<std::string> result = randomArray(size);
        std::sort(result.begin(), result.end());
        std::reverse(result.begin(), result.end());
        return result;
    }

    std::vector<std::string> almostSortedArray(int size) {
        std::vector<std::string> result = randomArray(size);
        std::sort(result.begin(), result.end());
        int swaps = std::max(1, size / 20);
        std::uniform_int_distribution<int> indexDistribution(0, size - 1);
        for (int i = 0; i < swaps; ++i) {
            int first = indexDistribution(randomEngine);
            int second = indexDistribution(randomEngine);
            std::swap(result[first], result[second]);
        }
        return result;
    }

    std::vector<std::string> commonPrefixArray(int size) {
        std::vector<std::string> result;
        result.reserve(size);
        std::string prefix = "CommonPrefixForStringSortingExperiment";
        for (int i = 0; i < size; ++i) {
            result.push_back(prefix + randomString());
        }
        return result;
    }

private:
    std::mt19937 randomEngine;
    const std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#%:;^&*()-.";

    std::string randomString() {
        std::uniform_int_distribution<int> lengthDistribution(10, 200);
        std::uniform_int_distribution<int> charDistribution(0, static_cast<int>(alphabet.size()) - 1);
        int length = lengthDistribution(randomEngine);
        std::string result;
        result.reserve(length);
        for (int i = 0; i < length; ++i) {
            result.push_back(alphabet[charDistribution(randomEngine)]);
        }
        return result;
    }
};

class StringSortTester {
public:
    struct Result {
        long long timeUs;
        long long charComparisons;
    };

    Result run(const std::string& algorithm, std::vector<std::string> data) {
        charComparisons = 0;
        auto start = std::chrono::high_resolution_clock::now();

        if (algorithm == "standard_quick_sort") {
            standardQuickSort(data, 0, static_cast<int>(data.size()) - 1);
        } else if (algorithm == "standard_merge_sort") {
            std::vector<std::string> buffer(data.size());
            standardMergeSort(data, buffer, 0, static_cast<int>(data.size()));
        } else if (algorithm == "string_quick_sort") {
            a1q::stringQuickSort(data, 0, static_cast<int>(data.size()) - 1, 0, &charComparisons);
        } else if (algorithm == "string_merge_sort_lcp") {
            std::vector<std::string> buffer(data.size());
            a1m::stringMergeSort(data, buffer, 0, static_cast<int>(data.size()), 0, &charComparisons);
        } else if (algorithm == "msd_radix_sort") {
            std::vector<std::string> buffer(data.size());
            a1r::msdRadixSort(data, buffer, 0, static_cast<int>(data.size()), 0);
        } else if (algorithm == "msd_radix_quick_sort") {
            std::vector<std::string> buffer(data.size());
            a1rq::msdRadixQuickSort(data, buffer, 0, static_cast<int>(data.size()), 0, &charComparisons);
        }

        auto finish = std::chrono::high_resolution_clock::now();
        long long timeUs = std::chrono::duration_cast<std::chrono::microseconds>(finish - start).count();
        return {timeUs, charComparisons};
    }

private:
    long long charComparisons = 0;

    int compareStrings(const std::string& first, const std::string& second, int knownLcp = 0) {
        int i = knownLcp;
        int firstSize = static_cast<int>(first.size());
        int secondSize = static_cast<int>(second.size());
        while (i < firstSize && i < secondSize) {
            ++charComparisons;
            if (first[i] < second[i]) {
                return -1;
            }
            if (first[i] > second[i]) {
                return 1;
            }
            ++i;
        }
        if (firstSize == secondSize) {
            return 0;
        }
        return firstSize < secondSize ? -1 : 1;
    }

    void standardQuickSort(std::vector<std::string>& a, int left, int right) {
        if (left >= right) {
            return;
        }
        std::string pivot = a[left + (right - left) / 2];
        int i = left;
        int j = right;
        while (i <= j) {
            while (compareStrings(a[i], pivot) < 0) {
                ++i;
            }
            while (compareStrings(a[j], pivot) > 0) {
                --j;
            }
            if (i <= j) {
                std::swap(a[i], a[j]);
                ++i;
                --j;
            }
        }
        if (left < j) {
            standardQuickSort(a, left, j);
        }
        if (i < right) {
            standardQuickSort(a, i, right);
        }
    }

    void standardMergeSort(std::vector<std::string>& a, std::vector<std::string>& buffer, int left, int right) {
        if (right - left <= 1) {
            return;
        }
        int middle = left + (right - left) / 2;
        standardMergeSort(a, buffer, left, middle);
        standardMergeSort(a, buffer, middle, right);
        int i = left;
        int j = middle;
        int k = left;
        while (i < middle && j < right) {
            if (compareStrings(a[i], a[j]) <= 0) {
                buffer[k++] = a[i++];
            } else {
                buffer[k++] = a[j++];
            }
        }
        while (i < middle) {
            buffer[k++] = a[i++];
        }
        while (j < right) {
            buffer[k++] = a[j++];
        }
        for (int index = left; index < right; ++index) {
            a[index] = buffer[index];
        }
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    StringGenerator generator;
    StringSortTester tester;
    std::ofstream report("a1_results.csv");

    std::vector<std::string> algorithms = {
        "standard_quick_sort",
        "standard_merge_sort",
        "string_quick_sort",
        "string_merge_sort_lcp",
        "msd_radix_sort",
        "msd_radix_quick_sort"
    };

    std::vector<std::pair<std::string, std::vector<std::string>>> datasets = {
        {"random", generator.randomArray(3000)},
        {"reversed", generator.reversedArray(3000)},
        {"almost_sorted", generator.almostSortedArray(3000)},
        {"common_prefix", generator.commonPrefixArray(3000)}
    };

    constexpr int repeats = 5;
    report << "dataset,size,algorithm,avg_time_us,avg_char_comparisons\n";

    for (const auto& dataset : datasets) {
        for (int size = 100; size <= 3000; size += 100) {
            std::vector<std::string> data(dataset.second.begin(), dataset.second.begin() + size);
            for (const std::string& algorithm : algorithms) {
                long long totalTime = 0;
                long long totalComparisons = 0;
                for (int repeat = 0; repeat < repeats; ++repeat) {
                    StringSortTester::Result result = tester.run(algorithm, data);
                    totalTime += result.timeUs;
                    totalComparisons += result.charComparisons;
                }
                report << dataset.first << ','
                       << size << ','
                       << algorithm << ','
                       << totalTime / repeats << ','
                       << totalComparisons / repeats << '\n';
            }
        }
    }

    return 0;
}
