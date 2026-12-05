//
// Created by kapil on 5.12.2026.
//
#include <bits/stdc++.h>

using namespace std;
using ll = long long;

template<typename Func>
auto attach_timer(Func&& func) {
    const auto start = chrono::high_resolution_clock::now();
    decltype(auto) result = std::invoke(std::forward<Func>(func));
    const auto end = chrono::high_resolution_clock::now();
    const auto duration = end - start;
    cout << "Time: " << chrono::duration_cast<chrono::milliseconds>(duration).count() << "ms\n";

    return result;
}

int main() {
    vector<function<ll(ll)>> v;

    fstream f("../inp/day5.txt");
    string line;
    getline(f, line);

    istringstream ss(line);
    string s;
    while (ss >> s) {
        string sub = s.substr(1, s.length() - 2);

        if (sub.size() == 1) {
            int dig = sub[0]-'0';
            v.emplace_back([dig](ll x) { return x*10 + dig; });
            continue;
        }

        if (sub[0] == '*') {
            int dig = sub[1]-'0';
            v.emplace_back([dig](ll x) { return x * dig; });
            continue;
        }

        if (sub[0] == '/') {
            int dig = sub[1]-'0';
            v.emplace_back([dig](ll x) { return x / dig; });
            continue;
        }

        if (sub == "oct") {
            v.emplace_back([](ll x) -> ll {
                ll res = 0;
                int p = 1;
                while (x > 0) {
                    int rem = x & 0b111; // last three bits
                    res += rem * p;

                    p *= 10;
                    x >>= 3;
                }

                return res;
            });

            continue;
        }

        if (sub == "bksp") {
            v.emplace_back([](ll x) -> ll {
                return x/10;
            });

            continue;
        }

        int digA = sub[0]-'0';
        int digB = sub[3]-'0';

        v.emplace_back([digA, digB](ll x) -> ll {
            ll res = 0;
            int p = 1;
            do {
                int d = x % 10;
                if (d == digA) d = digB;

                res += d * p;
                p *= 10;
                x /= 10;
            } while (x != 0);

            return res;
        });
    }

    auto part_one = [&]() {
        constexpr int MAX_DEPTH = 3;
        unordered_map<ll, int> visited;
        ll sum = 0;
        function<void(int, ll)> search = [&](int depth, ll value) {
            if (visited.contains(value)) {
                if (visited[value] <= depth) return;
            } else {
                sum += value;
            }

            visited[value] = depth;

            if (depth == MAX_DEPTH) return;
            for (int i = 0; i < v.size(); i++) {
                search(depth+1, v[i](value));
            }
        };

        search(0, 0);

        return sum;
    };

    auto part_two = [&]() {
        unordered_map<ll, int> visited;
        ll sum = 0;
        function<void(int, ll)> search = [&](int depth, ll value) {
            if (value > 9999) return;
            if (visited.contains(value)) {
                if (visited[value] <= depth) return;
            } else {
                sum += value;
            }

            visited[value] = depth;

            for (int i = 0; i < v.size(); i++) {
                search(depth+1, v[i](value));
            }
        };

        search(0, 0);

        return sum;
    };

    cout << attach_timer(part_one) << "\n";
    cout << attach_timer(part_two) << "\n";
}