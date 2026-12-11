class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int m = s.size(), n = t.size();
        if (m > n) return false;

        // suf[i] = latest index in t where s[i..] can start (-1 if impossible)
        vector<int> suf(m + 1, -1);
        suf[m] = n;
        for (int i = m - 1, j = n - 1; i >= 0; --i) {
            while (j >= 0 && t[j] != s[i]) --j;
            suf[i] = j;
            if (j >= 0) --j;
        }

        // j = first unused index of t after greedily matching s[0..i-1]
        for (int i = 0, j = 0; i < m; ++i) {
            // Use t[j] for the wildcard; s[i+1..] must start after j
            if (j < suf[i + 1]) return true;

            // Otherwise match s[i] normally
            while (j < n && t[j] != s[i]) ++j;
            if (j == n) return false;
            ++j;
        }

        return true;
    }
};