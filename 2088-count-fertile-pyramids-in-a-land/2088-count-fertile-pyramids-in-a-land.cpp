class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();

        auto count = [&](bool fromBottom) {
            int total = 0;
            vector<int> prev(n + 2, 0), cur(n + 2, 0);

            for (int i = 0; i < m; ++i) {
                const vector<int>& row = grid[fromBottom ? m - 1 - i : i];
                for (int c = 1; c <= n; ++c) {
                    if (row[c - 1]) {
                        cur[c] = 1 + min({prev[c - 1], prev[c], prev[c + 1]});
                        total += cur[c] - 1;   
                    } else {
                        cur[c] = 0;
                    }
                }
                swap(prev, cur);
            }
            return total;
        };
        return count(true) + count(false);
    }
};