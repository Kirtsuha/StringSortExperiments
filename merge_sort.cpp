// A1m_merge_sort_lcp.cpp
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

static vector<string> arr;

int lcp(const string &a, const string &b) {
    int n = min(a.size(), b.size());
    int i = 0;
    while (i < n && a[i] == b[i]) i++;
    return i;
}

bool lcpLess(const string &a, const string &b) {
    int i = 0, n = min(a.size(), b.size());
    while (i < n && a[i] == b[i]) i++;

    if (i == n) return a.size() < b.size();
    return a[i] < b[i];
}

void merge(int l, int m, int r, vector<string> &tmp) {
    int i = l, j = m, k = l;
    while (i < m && j < r) {
        if (lcpLess(arr[i], arr[j])) tmp[k++] = move(arr[i++]);
        else tmp[k++] = move(arr[j++]);
    }
    while (i < m) tmp[k++] = move(arr[i++]);
    while (j < r) tmp[k++] = move(arr[j++]);

    for (int t = l; t < r; t++) arr[t] = move(tmp[t]);
}

void mergeSort(int l, int r, vector<string> &tmp) {
    if (r - l <= 1) return;
    int m = (l + r) / 2;
    mergeSort(l, m, tmp);
    mergeSort(m, r, tmp);
    merge(l, m, r, tmp);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    arr.resize(n);

    for (int i = 0; i < n; i++) cin >> arr[i];

    vector<string> tmp(n);
    mergeSort(0, n, tmp);

    for (auto &s : arr) cout << s << "\n";
}