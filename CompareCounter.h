// CompareCounter.h
#pragma once
using namespace std;

struct CompareCounter {
    long long cmp = 0;

    bool less(const string &a, const string &b) {
        cmp++;
        return a < b;
    }

    bool greater(const string &a, const string &b) {
        cmp++;
        return a > b;
    }

    int lcpCompare(const string &a, const string &b) {
        int i = 0;
        int n = min(a.size(), b.size());
        while (i < n && a[i] == b[i]) i++;
        cmp++;
        return (i < n ? (unsigned char)a[i] - (unsigned char)b[i]
                      : (int)a.size() - (int)b.size());
    }
};