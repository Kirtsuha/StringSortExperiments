// StringSortTester.h
#pragma once
#include <chrono>
#include <fstream>

#include "CompareCounter.h"
using namespace std;

class StringSortTester {
public:
    struct Result {
        string algo;
        string type;
        int n;
        double timeMs;
        long long comparisons;
    };

    vector<Result> results;

    template<typename Func>
    Result run(const string &name, const string &type, int n, vector<string> a, Func f) {
        auto start = chrono::high_resolution_clock::now();

        CompareCounter counter;
        f(a, counter);

        auto end = chrono::high_resolution_clock::now();

        double ms = chrono::duration<double, milli>(end - start).count();

        return {
            name,
            type,
            n,
            ms,
            counter.cmp
        };
    }

    void saveCSV(const string &filename) {
        ofstream out(filename);
        out << "algo,type,n,time_ms,comparisons\n";
        for (auto &r : results) {
            out << r.algo << ","
                << r.type << ","
                << r.n << ","
                << r.timeMs << ","
                << r.comparisons << "\n";
        }
    }
};