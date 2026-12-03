//
// Created by kapil on 3.12.2026.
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
    vector<string> v;

    fstream f("../inp/day3.txt");
    string s;
    while (getline(f, s)) {
        v.push_back(s);
    }

    auto N = v.size();
    auto part_one = [&]() {
        ll count = 0;
        for (int i = 0; i < N-1; i++) {
            for (int j = 0; j < N-1; j++) {
                if (v[i][j] != '#') continue;

                auto check = [&](int x) {
                    return v[i+x][j] == '#' && v[i][j+x] == '#' && v[i+x][j+x] == '#';
                };

                for (int k = 1; k < N-max(i,j); k++) {
                    count += check(k);
                }
            }
        }

        return count;
    };

    auto part_two = [&]() {
        ll count = 0;
        auto distSq = [](int ax, int ay, int bx, int by) {
            return (bx-ax)*(bx-ax)+(by-ay)*(by-ay); // no sqrt cause fast + don't need to know the actual dist
        };

        vector<pair<int,int>> points;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (v[i][j] == '#') {
                    points.emplace_back(i,j);
                }
            }
        }

        for (int i = 0; i < points.size(); i++) {
            auto [x, y] = points[i];
            map<int, vector<pair<int, int>>> dists;
            for (int j = i+1; j < points.size(); j++) {
                auto [px, py] = points[j];
                dists[distSq(x, y, px, py)].emplace_back(px, py);
            }

            for (const auto& [dist, ps] : dists) {
                for (int j = 0; j < ps.size()-1; j++) {
                    auto [caX, caY] = ps[j];
                    for (int k = j+1; k < ps.size(); k++) {
                        auto [cbX, cbY] = ps[k];

                        // dist between candA and candB should be a*sqrt(2) -> 2*a^2
                        auto d = distSq(caX, caY, cbX, cbY);
                        if (d != dist*2) continue;

                        // dist between candC and beg == a*sqrt(2) and a between candA/candB
                        for (int l = 0; l < points.size(); l++) {
                            auto [ccX, ccY] = points[l];

                            if (distSq(x, y, ccX, ccY) != dist*2) continue;
                            if (distSq(cbX, cbY, ccX, ccY) != dist) continue;
                            if (distSq(caX, caY, ccX, ccY) != dist) continue;

                            count++;
                            break;
                        }
                    }
                }
            }
        }

        return count;
    };

    cout << attach_timer(part_one) << "\n";
    cout << attach_timer(part_two) << "\n";
}