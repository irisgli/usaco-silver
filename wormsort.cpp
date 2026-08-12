#include <bits/stdc++.h>
using namespace std;

struct Wormhole {
    int a;
    int b;
    int width;
};

class UnionFind {
private:
    vector<int> parent;
    vector<int> size;
    vector<vector<int>> members;

public:
    UnionFind(int n) {
        parent.resize(n);
        size.assign(n, 1);
        members.resize(n);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
            members[i].push_back(i);
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    bool connected(int a, int b) {
        return find(a) == find(b);
    }

    int unite(int a, int b, const vector<int>& cowAt, const vector<int>& positionOfCow) {
        int rootA = find(a);
        int rootB = find(b);

        if (rootA == rootB) {
            return 0;
        }

        if (size[rootA] > size[rootB]) {
            swap(rootA, rootB);
        }

        int newlyFixed = 0;

        for (int barn : members[rootA]) {
            if (find(cowAt[barn]) == rootB) {
                newlyFixed++;
            }

            int otherBarn = positionOfCow[barn];
            if (find(otherBarn) == rootB) {
                newlyFixed++;
            }
        }

        parent[rootA] = rootB;
        size[rootB] += size[rootA];

        for (int barn : members[rootA]) {
            members[rootB].push_back(barn);
        }

        members[rootA].clear();

        return newlyFixed;
    }
};

int main() {
    freopen("wormsort.in", "r", stdin);
    freopen("wormsort.out", "w", stdout);

    int n, m;
    cin >> n >> m;

    vector<int> cowAt(n);
    vector<int> positionOfCow(n);

    int notFixed = 0;

    for (int i = 0; i < n; i++) {
        cin >> cowAt[i];
        cowAt[i]--;

        positionOfCow[cowAt[i]] = i;

        if (cowAt[i] != i) {
            notFixed++;
        }
    }

    vector<Wormhole> wormholes(m);

    for (int i = 0; i < m; i++) {
        cin >> wormholes[i].a >> wormholes[i].b >> wormholes[i].width;
        wormholes[i].a--;
        wormholes[i].b--;
    }

    if (notFixed == 0) {
        cout << -1 << '\n';
        return 0;
    }

    sort(wormholes.begin(), wormholes.end(), [](const Wormhole& x, const Wormhole& y) {
        return x.width > y.width;
    });

    UnionFind uf(n);

    for (const Wormhole& w : wormholes) {
        notFixed -= uf.unite(w.a, w.b, cowAt, positionOfCow);

        if (notFixed == 0) {
            cout << w.width << '\n';
            return 0;
        }
    }

    return 0;
}
