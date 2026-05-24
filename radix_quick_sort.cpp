
#include <iostream>
#include <string>
#include <vector>
using namespace std;

static vector<string> a;
static const int THRESHOLD = 74;

char getChar(const string &s, int d) {
    return d < (int)s.size() ? s[d] : 0;
}

// 3-way quicksort
void quicksort(int l, int r, int d) {
    if (r - l <= 1) return;

    int lt = l, gt = r - 1;
    char pivot = getChar(a[l], d);
    int i = l + 1;

    while (i <= gt) {
        char c = getChar(a[i], d);
        if (c < pivot) swap(a[lt++], a[i++]);
        else if (c > pivot) swap(a[i], a[gt--]);
        else i++;
    }

    quicksort(l, lt, d);
    if (pivot != 0) quicksort(lt, gt + 1, d + 1);
    quicksort(gt + 1, r, d);
}

void msbRadix(int l, int r, int d) {
    if (r - l <= 1) return;

    if (r - l < THRESHOLD) {
        quicksort(l, r, d);
        return;
    }

    vector<int> cnt(256, 0);

    for (int i = l; i < r; i++) {
        cnt[(unsigned char)getChar(a[i], d)]++;
    }

    vector<int> pos(256, 0);
    int sum = l;
    for (int i = 0; i < 256; i++) {
        pos[i] = sum;
        sum += cnt[i];
    }

    vector<string> tmp(r - l);

    for (int i = l; i < r; i++) {
        unsigned char c = getChar(a[i], d);
        tmp[pos[c] - l] = a[i];
        pos[c]++;
    }

    for (int i = l; i < r; i++) {
        a[i] = tmp[i - l];
    }

    for (int i = 0; i < 256; i++) {
        int start = (i == 0 ? l : pos[i - 1]);
        int end = pos[i];
        if (end - start > 1) {
            msbRadix(start, end, d + 1);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    a.resize(n);

    for (int i = 0; i < n; i++) cin >> a[i];

    if (n > 0) msbRadix(0, n, 0);

    for (auto &s : a) cout << s << "\n";
}