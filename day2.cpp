#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    string s;
    cin >> s;

    auto get_off = [](char c) {
        if(c == 'r') return 0;
        if(c == 'o') return 1;
        if(c == 'y') return 2;
        if(c == 'g') return 3;
        if(c == 'b') return 4;
        if(c == 'v') return 5;
    };
    
    auto calc_dist = [&]() {
        ll dist = 0;
        int last = 0;
        for(char c : s) {
            int off = get_off(c);
            if(last < off) {
                dist += off-last;
            } else {
                dist += 6-last+off;
            }

            last = off;
        }

        return dist;
    };

    cout << calc_dist() << "\n";

    auto farther = [](char c) {
        if(c == 'r') return 0;
        if(c == 'v') return 1;
        if(c == 'b') return 2;
        if(c == 'g') return 3;
        if(c == 'y') return 4;
        if(c == 'o') return 5;
    };

    sort(s.begin(), s.end(), [&](char a, char b) {
        return farther(a) < farther(b);
    });

    cout << s << "\n";
    cout << calc_dist() << "\n";
}
