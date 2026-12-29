class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> need(n, 0);
        for (const auto& e : edges) {
            need[e[1]] |= 1 << e[0];
        }

        const int full = (1 << n) - 1;
        vector<int> dp(1 << n, -1);   // -1 = unreachable
        dp[0] = 0;

        for (int mask = 0; mask < full; ++mask) {
            if (dp[mask] < 0) continue;

            int pos = __builtin_popcount(mask) + 1;

            // iterate over the nodes not yet placed
            for (int rest = full ^ mask; rest; rest &= rest - 1) {
                int i = __builtin_ctz(rest);
                if ((mask & need[i]) != need[i]) continue;

                int next = mask | (1 << i);
                dp[next] = max(dp[next], dp[mask] + score[i] * pos);
            }
        }
        return dp[full];
    }
};