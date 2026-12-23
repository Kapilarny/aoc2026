//
// Created by kapil on 13.12.2026.
//
#include <assert.h>
#include <bits/stdc++.h>

using namespace std;
using ll = long long;

template<typename Func>
static auto attach_timer(Func&& func) {
    const auto start = chrono::high_resolution_clock::now();
    decltype(auto) result = std::invoke(std::forward<Func>(func));
    const auto end = chrono::high_resolution_clock::now();
    const auto duration = end - start;
    cout << "Time: " << chrono::duration_cast<chrono::milliseconds>(duration).count() << "ms\n";

    return result;
}

/**
Seed: abcde
Password start: 60
Password length: 8
*/
int main() {
    fstream f("../inp/day8.txt");

    string input_seed;
    getline(f, input_seed);
    input_seed = input_seed.substr(6);

    string t;
    getline(f, t);
    ll start = stoll(t.substr(16));
    getline(f, t);
    ll len = stoll(t.substr(17));

    auto read_from_seed = [](const string& s, const ll L, ll R) {
        string res;
        while (R >= L) {
            res += s[R];
            R--;
        }
        return res;
    };

    auto extend_seed = [](string s, const ll target) {
        ll i = 0;
        while (s.size() < target) {
            ll R = i*2;

            while (R >= i && s.size() < target) {
                s += s[R];
                R--;
            }

            i++;
        }

        return s;
    };

    auto part_one = [&]() {
        string seed = input_seed;
        ll target = start+len-1;
        seed = extend_seed(seed, target);

        return seed.substr(seed.size()-len);
    };

    auto part_two = [&]() {
        start += 100000000000000;

        string seed = input_seed;
        ll target = start+len;

        ll x = start - 1 - input_seed.size();
        ll n = (sqrtl(8.0 * x + 1) - 1) / 2 + 1; // cancerrrr
        while (n*(n-1) / 2 > x) n--;
        while (n*(n+1) / 2 <= x) n++;

        seed = extend_seed(seed, (n+1)*2-1);

        // read last two
        const string a = read_from_seed(seed, n-1, (n-1)*2);
        const string b = read_from_seed(seed, n, n*2);

        const string f = a+b;
        ll c_beg = input_seed.size() + (n*(n-1))/2;

        return f.substr(target-1-c_beg-len, len);
    };


    cout << attach_timer(part_one) << endl;
    cout << attach_timer(part_two) << endl;
}