//
// Created by kapil on 15.12.2026.
//
#include <assert.h>
#include <bits/stdc++.h>

using namespace std;
using ll = long long;

template<typename Func>
auto attach_timer(Func &&func) {
    const auto start = chrono::high_resolution_clock::now();
    decltype(auto) result = std::invoke(std::forward<Func>(func));
    const auto end = chrono::high_resolution_clock::now();
    const auto duration = end - start;
    cout << "Time: " << chrono::duration_cast<chrono::microseconds>(duration).count() << "us\n";

    return result;
}

vector<string> split(const string &s, char c) {
    vector<string> res;
    stringstream ss(s);
    string x;
    while (getline(ss, x, c)) {
        res.push_back(x);
    }

    return res;
}

struct line_traverse {
    int dist;
    int curr;
    int parent;
    pair<int, int> block;
};

int main() {
    fstream f("../inp/day6.txt");
    string line;

    vector<vector<int> > g;
    unordered_map<int, int> lookup; // id -> graph indice
    unordered_map<int, int> rev_lookup; // graph indice -> id

    while (getline(f, line)) {
        auto fst = split(line, '-');
        const auto x = stoi(fst[0]);

        if (!lookup.contains(x)) {
            g.emplace_back();
            lookup[x] = g.size() - 1;
            rev_lookup[lookup[x]] = x;
        }

        const auto parent = lookup[x];
        const auto snd = split(fst[1], ',');
        for (const auto &i: snd) {
            const auto el = stoi(i);

            if (!lookup.contains(el)) {
                g.emplace_back();
                lookup[el] = g.size() - 1;
                rev_lookup[lookup[el]] = el;
            }

            const auto child = lookup[el];
            g[parent].push_back(child);
            g[child].push_back(parent);
        }
    }

    int grid_w = 0;

    auto part_one = [&]() {
        vector<int> corners; // graph indices
        for (int i = 0; i < g.size(); i++) {
            const auto &p = g[i];
            if (p.size() == 2) {
                corners.push_back(i);
            }
        }

        assert(corners.size() == 4);

        // pass in only the corner
        // returns middle point, len of side of the grid
        auto traverse_diagonal = [&](int a) -> pair<int, int> {
            queue<int> q;
            q.emplace(a);

            unordered_set<int> v_set;
            vector<int> visited;
            visited.push_back(a);

            int steps = 0;
            bool odd = true;
            while (!q.empty()) {
                queue<int> nq;
                unordered_map<int, int> visited_iter;

                int np = -1;
                while (!q.empty()) {
                    const auto g_idx = q.front();
                    q.pop();

                    for (const auto &i: g[g_idx]) {
                        if (v_set.contains(i)) continue;

                        if (!odd) {
                            visited_iter[i]++;
                            if (visited_iter[i] == 2) {
                                np = i;
                            }
                        } else {
                            nq.push(i);
                        }
                    }
                    v_set.insert(g_idx);
                }

                if (!odd) {
                    nq.push(np);
                    visited.push_back(np);
                }

                steps++;
                odd = !odd;
                q.swap(nq);
            }

            return {(steps + 1) / 2, visited[visited.size() / 2]};
        };

        auto [len, ans] = traverse_diagonal(corners[0]);
        grid_w = len;
        return rev_lookup[ans];
    };

    auto part_two = [&]() {
        auto generate_blockers = [&](int x, pair<int, int> op_pair) {
            unordered_map<int, int> m;

            vector<int> t{x, op_pair.first, op_pair.second};
            for (auto &i: t) {
                for (auto &j: g[i]) {
                    m[j]++;
                }
            }

            pair<int, int> b{};
            for (auto &[g_idx, conn]: m) {
                if (conn == 2) {
                    if (b.first == 0) {
                        b.first = g_idx;
                    } else {
                        b.second = g_idx;
                        break;
                    }
                }
            }

            return b;
        };

        unordered_map<int, int> marked;

        auto run_trav_mark = [&](line_traverse t) {
            while (true) {
                marked[t.curr] = t.dist;

                int np = -1;
                for (auto &i: g[t.curr]) {
                    if (i == t.block.first || i == t.block.second || i == t.parent) continue;
                    np = i;
                }

                if (np == -1) break;
                t.block = generate_blockers(np, t.block);
                t.dist++;
                t.parent = t.curr;
                t.curr = np;
            }
        };

        auto create_traversals = [&](int x) {
            auto &start_points = g[x];
            assert(start_points.size() == 4);

            auto find_opposite_pairs = [&]() -> pair<pair<int, int>, pair<int, int> > {
                auto point = start_points[0];

                pair<int, int> p1{};
                pair<int, int> p2{};
                for (int i = 1; i < start_points.size(); i++) {
                    auto &snd_points = g[start_points[i]];

                    int found = false;
                    for (auto &p: snd_points) {
                        if (p == x) continue;

                        if (ranges::find(g[point], p) != g[point].end()) {
                            found = true;
                            break;
                        }
                    }

                    if (!found) {
                        p1.first = 0;
                        p1.second = i;
                        break;
                    }
                }

                for (int i = 0; i < 4; i++) {
                    if (i == p1.first || i == p1.second) continue;
                    if (p2.first == 0) {
                        p2.first = i;
                        continue;
                    }

                    p2.second = i;
                    break;
                }

                p1.first = start_points[p1.first];
                p1.second = start_points[p1.second];

                p2.first = start_points[p2.first];
                p2.second = start_points[p2.second];

                return {p1, p2};
            };

            auto construct_trav = [&](pair<int, int> a, pair<int, int> b) -> pair<line_traverse, line_traverse> {
                line_traverse t_a{};
                t_a.curr = a.first;
                t_a.parent = x;
                t_a.dist = 1;
                t_a.block = generate_blockers(a.first, b);

                line_traverse t_b{};
                t_b.curr = a.second;
                t_b.parent = x;
                t_b.dist = 1;
                t_b.block = generate_blockers(a.second, b);

                return {t_a, t_b};
            };

            const auto [pa, pb] = find_opposite_pairs();
            auto [ta1, ta2] = construct_trav(pa, pb);
            auto [tb1, tb2] = construct_trav(pb, pa);


            return std::array{ta1, ta2, tb1, tb2};
        };

        // returns intersection point (g_idx) and distance from line origin
        auto run_trav_intersect = [&](line_traverse t) -> pair<int, int> {
            while (true) {
                if (marked.contains(t.curr)) {
                    // cout << "intersection: " << t.curr << " " << t.dist << " - " << marked[t.curr] << "\n";
                    return {t.curr, t.dist};
                }

                int np = -1;
                for (auto &i: g[t.curr]) {
                    if (i == t.block.first || i == t.block.second || i == t.parent) continue;
                    np = i;
                }

                if (np == -1) break;
                t.block = generate_blockers(np, t.block);
                t.dist++;
                t.parent = t.curr;
                t.curr = np;
            }

            return {-1, -1};
        };

        unordered_map<int, pair<int, int> > grid_coord;
        grid_coord[lookup[1]] = {47, 30};
        grid_coord[lookup[2]] = {29, 59};
        auto run_trav_assign_coord = [&](line_traverse t, pair<int, int> base, const pair<int, int> &move) {
            while (true) {
                base.first += move.first;
                base.second += move.second;

                grid_coord[t.curr] = base;

                int np = -1;
                for (auto &i: g[t.curr]) {
                    if (i == t.block.first || i == t.block.second || i == t.parent) continue;
                    np = i;
                }

                if (np == -1) break;
                t.block = generate_blockers(np, t.block);
                t.dist++;
                t.parent = t.curr;
                t.curr = np;
            }
        };

        // returns intersection point
        auto run_trav_intersect_coord = [&](line_traverse t) -> pair<int, int> {
            while (true) {
                if (grid_coord.contains(t.curr)) {
                    return grid_coord[t.curr];
                }

                int np = -1;
                for (auto &i: g[t.curr]) {
                    if (i == t.block.first || i == t.block.second || i == t.parent) continue;
                    np = i;
                }

                if (np == -1) break;
                t.block = generate_blockers(np, t.block);
                t.dist++;
                t.parent = t.curr;
                t.curr = np;
            }

            return {-1, -1};
        };

        auto line1travs = create_traversals(lookup[1]);
        auto line2travs = create_traversals(lookup[2]);
        auto line3travs = create_traversals(lookup[3]);

        for (auto &trav: line1travs) {
            run_trav_mark(trav);
        }

        for (int i = 0; i < line2travs.size(); i++) {
            auto &trav = line2travs[i];

            const auto [intersection_point, dist] = run_trav_intersect(trav);
            if (intersection_point == -1) continue;

            if (dist == 29) {
                run_trav_assign_coord(trav, {29, 59}, {0, -1});

                // worst code of my life
                int idx;
                if (i == 0) {
                    idx = 1;
                } else if (i == 1) {
                    idx = 0;
                } else if (i == 2) {
                    idx = 3;
                } else {
                    idx = 2;
                }

                run_trav_assign_coord(line2travs[idx], {intersection_point, idx}, {0, 1});
            } else if (dist == 18) {
                run_trav_assign_coord(trav, {29, 59}, {1, 0});

                int idx;
                if (i == 0) {
                    idx = 1;
                } else if (i == 1) {
                    idx = 0;
                } else if (i == 2) {
                    idx = 3;
                } else {
                    idx = 2;
                }

                run_trav_assign_coord(line2travs[idx], {intersection_point, idx}, {-1, 0});
            }
        }

        auto ans_travs = create_traversals(lookup[2026]);
        vector<pair<int, int> > intersections;
        for (auto &trav: ans_travs) {
            auto inters = run_trav_intersect_coord(trav);

            if (inters.first == -1) continue;
            intersections.push_back(inters);
        }

        pair<int, int> ans;
        for (auto &inter: intersections) {
            if (inter.first == 29) {
                ans.second = inter.second;
            } else {
                ans.first = inter.first;
            }
        }

        return format("{},{}", ans.first, ans.second);
    };

    cout << attach_timer(part_one) << "\n";
    cout << attach_timer(part_two) << "\n";
}
