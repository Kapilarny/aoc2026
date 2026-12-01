//
// Created by kapil on 1.12.2026.
//

#include <bits/stdc++.h>

using namespace std;

using ll = long long;

int main() {
    vector<int> v;

    fstream f("../inp/day1.txt");
    string s;
    while (getline(f, s)) {
        v.push_back(stoi(s));
    }

    unordered_map<int, int> m;
    for (int i = 0; i < v.size(); i++) {
        m[v[i]]++;
    }

    map<int, vector<int>> rev;
    for (auto [first, second] : m) {
        rev[second].push_back(first);
    }

    auto first_part = [&]() -> ll {
        ll ans = 1;
        auto it = rev.rbegin();
        for (ll i = 0; i < 3 && it != rev.rend(); ++it) {
            for (int j = 0; j < 3; j++) {
                if (j == it->second.size()) break;
                i++;
                ans *= it->second[j];
            }
        }

        return ans;
    };

    auto second_part = [&]() -> ll {
        ll ans = 1;
        auto it = rev.begin();
        for (ll i = 0; i < 3 && it != rev.end(); ++it) {
            for (int j = 0; j < 3; j++) {
                if (j == it->second.size()) break;
                i++;
                ans *= it->second[j];
            }
        }

        return ans;
    };

    cout << "first: " << first_part() << "\n";
    cout << "second: " << second_part() << "\n";
}