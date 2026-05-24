
#include <string>
#include <vector>

#include "StringGenerator.h"
#include "StringSortTester.h"
#include "SorterAdapter.h"

using namespace std;

int main() {
    StringGenerator gen;
    StringSortTester tester;

    vector<int> sizes;
    for (int i = 100; i <= 3000; i += 100)
        sizes.push_back(i);

    for (int n : sizes) {
        auto baseRand = gen.randomArray(3000);
        auto baseRev  = gen.reversedArray(3000);
        auto baseA    = gen.almostSortedArray(3000);

        vector<pair<string, vector<string>>> sets = {
            {"random", baseRand},
            {"reversed", baseRev},
            {"almost", baseA}
        };

        for (auto &[type, base] : sets) {
            vector<string> data(base.begin(), base.begin() + n);

            auto r1 = tester.run("std_quick", type, n, data, stdQuickSort);
            tester.results.push_back(r1);

            auto r2 = tester.run("std_merge", type, n, data, stdMergeSort);
            tester.results.push_back(r2);

            auto r3 = tester.run("str_merge", type, n, data, stringMergeSort);
            tester.results.push_back(r3);

            auto r4 = tester.run("str_quick", type, n, data, stringQuickSort);
            tester.results.push_back(r4);

            auto r5 = tester.run("msd", type, n, data, msdRadix);
            tester.results.push_back(r5);

            auto r6 = tester.run("msd_quick", type, n, data, msdRadixQuick);
            tester.results.push_back(r6);
        }
    }

    tester.saveCSV("results/results.csv");
}