//
// Created by kapil on 4.12.2026.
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

    fstream f("../inp/day4.txt");
    string s;
    while (getline(f, s)) {
        v.push_back(s);
    }

    auto parse_str = [&](const string& str) {
        for (int len = 1; len <= str.size(); len++) {
            string pat = str.substr(0, len);

            bool mismatch = false;
            for (int i = len; i < str.size();) {
                for (char& c : pat) {
                    if (i == str.size()) break;
                    if (str[i] == '?') {
                        i++;
                        continue;
                    }

                    if (str[i] != c) {
                        if (c == '?') {
                            c = str[i];
                            i++;
                            continue;
                        }

                        mismatch = true;
                        break;
                    }

                    i++;
                }

                if (mismatch) {
                    break;
                }
            }


            if (!mismatch) {
                return len;
            }
        }

        // unreachable
        return -1;
    };

    auto part_one = [&]() {
        ll count = 0;
        for (const auto& str : v) {
            count += parse_str(str);
        }

        return count;
    };

    auto part_two = [&]() {
        ll count = 0;

        string all;
        for (const auto& str : v) {
            all.append(str);
        }

        return parse_str(all);
    };

    cout << attach_timer(part_one) << "\n";
    cout << attach_timer(part_two) << "\n";
}