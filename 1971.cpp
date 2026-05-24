#include <vector>
#include <numeric>
using namespace std;
class Solution {
public:
    bool validPath(int n, vector<vector<int>>& edges, int source, int destination) {
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0); 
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
        for (const auto& edge : edges) {
            uni(edge[0], edge[1]);
        }
        return find(find, source) == find(find, destination);
    }
};