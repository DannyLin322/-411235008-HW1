#include <vector>
#include <numeric>
using namespace std;
class Solution {
public:
    bool possibleBipartition(int n, vector<vector<int>>& dislikes) {
        vector<int> parent(n + 1);
        iota(parent.begin(), parent.end(), 0);
        vector<vector<int>> adj(n + 1);
        for (const auto& d : dislikes) {
            adj[d[0]].push_back(d[1]);
            adj[d[1]].push_back(d[0]);
        }
        auto find = [&](auto& self, int i) -> int {
            if (parent[i] == i) return i;
            return parent[i] = self(self, parent[i]);
        };
        auto uni = [&](int i, int j) {
            int rootI = find(find, i);
            int rootJ = find(find, j);
            if (rootI != rootJ) {
                parent[rootI] = rootJ;
            }
        };
        for (int i = 1; i <= n; i++) {
            for (int enemy : adj[i]) {
                if (find(find, i) == find(find, enemy)) {
                    return false;
                }
                uni(adj[i][0], enemy);
            }
        }

        return true;
    }
};