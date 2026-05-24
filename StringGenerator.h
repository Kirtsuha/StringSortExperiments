// StringGenerator.h
#pragma once
#include <chrono>
#include <random>
using namespace std;

class StringGenerator {
private:
    string alphabet;

    mt19937 rng;

    string genString(int minLen = 10, int maxLen = 200) {
        uniform_int_distribution<int> lenDist(minLen, maxLen);
        int len = lenDist(rng);

        string s;
        s.reserve(len);

        uniform_int_distribution<int> charDist(0, (int)alphabet.size() - 1);

        for (int i = 0; i < len; i++) {
            s.push_back(alphabet[charDist(rng)]);
        }
        return s;
    }

public:
    StringGenerator()
        : alphabet("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#%:;^&*()-"),
          rng((uint32_t)chrono::steady_clock::now().time_since_epoch().count()) {}

    vector<string> randomArray(int n) {
        vector<string> a(n);
        for (int i = 0; i < n; i++) a[i] = genString();
        return a;
    }

    vector<string> reversedArray(int n) {
        auto a = randomArray(n);
        sort(a.begin(), a.end());
        reverse(a.begin(), a.end());
        return a;
    }

    vector<string> almostSortedArray(int n, int swaps = 20) {
        auto a = randomArray(n);
        sort(a.begin(), a.end());

        uniform_int_distribution<int> dist(0, n - 1);

        for (int i = 0; i < swaps; i++) {
            int x = dist(rng), y = dist(rng);
            swap(a[x], a[y]);
        }
        return a;
    }
};