#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; long long k;
    if (!(cin >> n >> k)) return 0;
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int a, b; cin >> a >> b;
        if (a>=1 && a<=n && b>=1 && b<=n) {
            g[a].push_back(b);
            g[b].push_back(a);
        }
    }

    vector<int> parent(n + 1, 0);
    vector<int> order; order.reserve(n);
    // Root at 1 (tree is connected per problem statement)
    int root = 1;
    parent[root] = -1;
    vector<int> stack;
    stack.push_back(root);
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        order.push_back(u);
        for (int v : g[u]) {
            if (v == parent[u]) continue;
            if (parent[v] == 0) {
                parent[v] = u;
                stack.push_back(v);
            }
        }
    }

    // Compute subtree sizes in reverse order (postorder)
    vector<int> sz(n + 1, 0);
    for (int i = (int)order.size() - 1; i >= 0; --i) {
        int u = order[i];
        int s = 1;
        for (int v : g[u]) {
            if (parent[v] == u) s += sz[v];
        }
        sz[u] = s;
    }

    vector<int> good;
    good.reserve(n);
    for (int u = 1; u <= n; ++u) {
        long long largest = 0;
        // child subtrees
        for (int v : g[u]) {
            if (parent[v] == u) largest = max<long long>(largest, sz[v]);
        }
        // complement component (if u is not the root of whole tree)
        long long complement = (long long)n - sz[u];
        largest = max(largest, complement);
        if (largest <= k) good.push_back(u);
    }

    if (good.empty()) {
        cout << "None\n";
    } else {
        sort(good.begin(), good.end(), greater<int>());
        for (size_t i = 0; i < good.size(); ++i) {
            if (i) cout << ' ';
            cout << good[i];
        }
        cout << '\n';
    }
    return 0;
}
