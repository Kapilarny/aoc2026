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

static vector<string> split(const string& s, const char c) {
    vector<string> res;
    stringstream ss(s);
    string x;
    while (getline(ss, x, c)) {
        res.push_back(x);
    }

    return res;
}

struct lazy {
    lazy() = default;

    lazy(pair<int, int> v) : is_evaluated(true), value(v) {}

    lazy(int a_id, int b_id) : is_between(true) {
        data.between = { .a_id = a_id, .b_id = b_id };
    }

    lazy(int a_id, int x, int y) {
        data.from = { .a_id = a_id, .x = x, .y = y };
    }

    lazy(int a_id, int b_id, bool forward) : is_on_edge(true) {
        data.on_edge = { .a_id = a_id, .b_id = b_id, .forward = forward };
    }

    pair<int, int> value{};
    bool is_evaluated = false;
    bool is_between{};
    bool is_on_edge{};

    bool evaluating = false;

    union {
        struct {
            int a_id, b_id;
        } between;
        struct {
            int a_id;
            int x, y;
        } from;
        struct {
            int a_id;
            int b_id;
            bool forward;
        } on_edge;
    } data{};
};

int main() {
    fstream f("../inp/day7.txt");
    string line;

    unordered_map<string, int> identifier_map;
    unordered_map<int, string> reverse_identifier_map;

    unordered_map<int, vector<lazy>> m;
    int max_identifier = 0;

    auto get_identifier = [&](string s) {
        if (identifier_map.contains(s)) return identifier_map[s];
        identifier_map[s] = max_identifier++;

        return identifier_map[s];
    };

    while (getline(f, line)) {
        auto s = split(line, ' ');

        const auto& id = s[0];
        const auto root = get_identifier(id); // generate the identifier...

        if (s[2] == "at") {
            auto nums = split(s[3], ',');
            m[root].emplace_back(lazy(pair{stoi(nums[0]), stoi(nums[1])}));
            continue;
        }

        if (s[2] == "between") {
            auto b = get_identifier(s[3]);
            auto c = get_identifier(s[5]);
            m[root].emplace_back(lazy(b, c));

            // a between b and c implies -> b is {ax-|CxAx|, ay-|CyAy|}, and c is {ax+|AxBx|, ay+|AyBy|}
            m[b].emplace_back(lazy(root, c, false));
            m[c].emplace_back(lazy(root, b, true));

            continue;
        }

        auto nums = split(s[2], ',');
        m[root].emplace_back(lazy(get_identifier(s[4]), stoi(nums[0]), stoi(nums[1])));
    }

    function<pair<int, int>(int)> evaluate_lazy = [&](int id) -> pair<int, int> {
        if (!m.contains(id)) return {-1, -1};

        for (auto& curr : m[id]) {
            if (curr.is_evaluated) return curr.value;

            if (curr.evaluating) continue;
            curr.evaluating = true;

            if (curr.is_between) {
                const auto& left = evaluate_lazy(curr.data.between.a_id);
                const auto& right = evaluate_lazy(curr.data.between.b_id);

                // the coords themselves should be >0 i think...
                if (left.first == -1 || right.first == -1) {
                    curr.evaluating = false;
                    continue;
                }

                curr.value = {(left.first+right.first)/2, (left.second+right.second)/2};
                curr.is_evaluated = true;
            } else if (curr.is_on_edge) {
                const auto& left = evaluate_lazy(curr.data.on_edge.a_id);
                const auto& right = evaluate_lazy(curr.data.on_edge.b_id);
                if (left.first == -1 || right.first == -1) {
                    curr.evaluating = false;
                    continue;
                }

                int mul = (curr.data.on_edge.forward ? 1 : -1);
                curr.value = { left.first + right.first * mul, left.second + right.second * mul };
                curr.is_evaluated = true;
            } else {
                const auto& from = evaluate_lazy(curr.data.from.a_id);

                if (from.first == -1) {
                    curr.evaluating = false;
                    continue;
                }

                curr.value = {from.first+curr.data.from.x, from.second+curr.data.from.y};
                curr.is_evaluated = true;
            }

            return curr.value;
        }

        return {-1, -1};
    };

    {
        auto [x, y] = evaluate_lazy(get_identifier("SHOVEL"));
        cout << x << "," << y << "\n";
    }

    {
        auto [x, y] = evaluate_lazy(get_identifier("X"));
        cout << x << "," << y << "\n";
    }
}
