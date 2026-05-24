
#pragma once
#include <algorithm>
#include <functional>
#include <string>
#include <vector>

#include "CompareCounter.h"

struct CompareCounter;
using namespace std;

void stdQuickSort(vector<string> a, CompareCounter &c) {
    sort(a.begin(), a.end(),
         [&](const string &x, const string &y) {
             return c.lcpCompare(x, y) < 0;
         });
}

void stdMergeSort(vector<string> a, CompareCounter &c) {
    stable_sort(a.begin(), a.end(),
         [&](const string &x, const string &y) {
             return c.lcpCompare(x, y) < 0;
         });
}

void stringMergeSort(vector<string> a, CompareCounter &c) {
    function<bool(const string&, const string&)> cmp =
        [&](const string &x, const string &y) {
            return c.lcpCompare(x, y) < 0;
    };

    function<void(int,int)> ms = [&](int l, int r) {
        if (r - l <= 1) return;
        int m = (l + r) / 2;

        ms(l, m);
        ms(m, r);

        vector<string> tmp;
        tmp.reserve(r - l);

        int i = l, j = m;
        while (i < m && j < r) {
            if (cmp(a[i], a[j])) tmp.push_back(a[i++]);
            else tmp.push_back(a[j++]);
        }
        while (i < m) tmp.push_back(a[i++]);
        while (j < r) tmp.push_back(a[j++]);

        for (int k = 0; k < tmp.size(); k++)
            a[l + k] = tmp[k];
    };

    ms(0, a.size());
}

char getC(const string &s, int d) {
    return d < (int)s.size() ? s[d] : 0;
}

void stringQuickSort(vector<string> a, CompareCounter &c) {
    function<void(int,int,int)> qs = [&](int l, int r, int d) {
        if (r - l <= 1) return;

        int lt = l, gt = r - 1;
        char pivot = getC(a[l], d);
        int i = l + 1;

        while (i <= gt) {
            char x = getC(a[i], d);
            c.cmp++;
            if (x < pivot) swap(a[lt++], a[i++]);
            else if (x > pivot) swap(a[i], a[gt--]);
            else i++;
        }

        qs(l, lt, d);
        if (pivot != 0) qs(lt, gt + 1, d + 1);
        qs(gt + 1, r, d);
    };

    qs(0, a.size(), 0);
}

void msdRadix(vector<string> a, CompareCounter &c) {
    function<char(const string&, int)> gc =
    [&](const string &s, int d) {
        c.cmp++;
        return d < (int)s.size() ? s[d] : 0;
};

    function<void(int,int,int)> msd = [&](int l, int r, int d) {
        if (r - l <= 1) return;

        vector<int> cnt(256, 0);

        for (int i = l; i < r; i++)
            cnt[(unsigned char)gc(a[i], d)]++;

        vector<int> pos(256);
        int sum = l;

        for (int i = 0; i < 256; i++) {
            pos[i] = sum;
            sum += cnt[i];
        }

        vector<string> tmp(r - l);

        for (int i = l; i < r; i++) {
            unsigned char ch = gc(a[i], d);
            tmp[pos[ch] - l] = a[i];
            pos[ch]++;
        }

        for (int i = l; i < r; i++)
            a[i] = tmp[i - l];

        for (int i = 0; i < 256; i++) {
            int L = (i == 0 ? l : pos[i - 1]);
            int R = pos[i];

            if (R - L > 1)
                msd(L, R, d + 1);
        }
    };

    msd(0, a.size(), 0);
}

void msdRadixQuick(vector<string> a, CompareCounter &c) {
    const int TH = 74;

    function<char(const string&, int)> gc =
    [&](const string &s, int d) {
        c.cmp++;
        return d < (int)s.size() ? s[d] : 0;
    };

    function<void(int,int,int)> qs = [&](int l, int r, int d) {
        if (r - l <= 1) return;

        int lt = l, gt = r - 1;
        char pivot = gc(a[l], d);
        int i = l + 1;

        while (i <= gt) {
            char x = gc(a[i], d);
            c.cmp++;
            if (x < pivot) swap(a[lt++], a[i++]);
            else if (x > pivot) swap(a[i], a[gt--]);
            else i++;
        }

        qs(l, lt, d);
        if (pivot != 0) qs(lt, gt + 1, d + 1);
        qs(gt + 1, r, d);
    };

    function<void(int,int,int)> msd = [&](int l, int r, int d) {
        if (r - l <= 1) return;
        if (r - l < TH) {
            qs(l, r, d);
            return;
        }

        vector<int> cnt(256, 0);
        for (int i = l; i < r; i++)
            cnt[(unsigned char)gc(a[i], d)]++;

        vector<int> pos(256);
        int sum = l;
        for (int i = 0; i < 256; i++) {
            pos[i] = sum;
            sum += cnt[i];
        }

        vector<string> tmp(r - l);

        for (int i = l; i < r; i++) {
            unsigned char ch = gc(a[i], d);
            tmp[pos[ch] - l] = a[i];
            pos[ch]++;
        }

        for (int i = l; i < r; i++)
            a[i] = tmp[i - l];

        for (int i = 0; i < 256; i++) {
            int L = (i == 0 ? l : pos[i - 1]);
            int R = pos[i];
            if (R - L > 1) msd(L, R, d + 1);
        }
    };

    msd(0, a.size(), 0);
}
