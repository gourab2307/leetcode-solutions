class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;

        auto diff = [&](int a, int b) {
            return (long long)nums[b] - nums[a];
        };

        vector<int> L(n, 1), R(n, 1);
        L[1] = 2;
        for (int i = 2; i < n; i++)
            L[i] = (diff(i - 1, i) == diff(i - 2, i - 1)) ? L[i - 1] + 1 : 2;

        R[n - 2] = 2;
        for (int i = n - 3; i >= 0; i--)
            R[i] = (diff(i, i + 1) == diff(i + 1, i + 2)) ? R[i + 1] + 1 : 2;

        int ans = 2;
        for (int i = 0; i < n; i++) {
            if (i + 1 < n) ans = max(ans, L[i] + 1);
            if (i > 0) ans = max(ans, R[i] + 1);

            if (i > 0 && i + 1 < n) {
                long long span = diff(i - 1, i + 1);
                if (span % 2 != 0) continue;

                long long d = span / 2;
                int len = 3;
                if (i >= 2 && diff(i - 2, i - 1) == d)
                    len += L[i - 1] - 1;
                if (i + 2 < n && diff(i + 1, i + 2) == d)
                    len += R[i + 1] - 1;

                ans = max(ans, len);
            }
        }
        return ans;
    }
};