
#include <iostream>
#include <string>
#include <vector>
using namespace std;

static vector<string> a;

char getChar(const string &s, int d) {
    return d < (int)s.size() ? s[d] : 0;
}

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    a.resize(n);

    for (int i = 0; i < n; i++) cin >> a[i];

    if (n > 0) quicksort(0, n, 0);

    for (auto &s : a) cout << s << "\n";
}