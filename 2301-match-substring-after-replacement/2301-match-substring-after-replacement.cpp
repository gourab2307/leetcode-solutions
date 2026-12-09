class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        unordered_map<char, unordered_set<char>> mp;

        for (auto &m : mappings) {
            mp[m[0]].insert(m[1]);
        }

        int n = s.size();
        int m = sub.size();

        for (int i = 0; i <= n - m; i++) {
            bool match = true;

            for (int j = 0; j < m; j++) {
                char a = sub[j];
                char b = s[i + j];

                // Same character needs no replacement
                if (a == b) continue;

                // Only direct replacement is allowed
                if (mp[a].find(b) == mp[a].end()) {
                    match = false;
                    break;
                }
            }

            if (match) return true;
        }

        return false;
    }
};