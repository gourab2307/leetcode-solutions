class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        a = s1;
        b = s2;
        memset(visited, 0, sizeof(visited));
        return dfs(0, 0, 0);
    }

private:
    string a, b;
    bool visited[41][41][2000];

    bool dfs(int i, int j, int diff) {
        int n = a.size(), m = b.size();
        if (i == n && j == m) return diff == 0;

        bool& seen = visited[i][j][diff + 1000];
        if (seen) return false;   // this state already failed
        seen = true;

        // Expand a number in s1, trying every way to split the digit run
        if (i < n && isdigit(a[i])) {
            int num = 0;
            for (int k = i; k < n && isdigit(a[k]); ++k) {
                num = num * 10 + (a[k] - '0');
                if (dfs(k + 1, j, diff + num)) return true;
            }
        }
        // Expand a number in s2
        else if (j < m && isdigit(b[j])) {
            int num = 0;
            for (int k = j; k < m && isdigit(b[k]); ++k) {
                num = num * 10 + (b[k] - '0');
                if (dfs(i, k + 1, diff - num)) return true;
            }
        }
        // Both sides aligned: the next letters must match
        else if (diff == 0) {
            if (i < n && j < m && a[i] == b[j])
                return dfs(i + 1, j + 1, 0);
        }
        // s1 is ahead: a wildcard in s1 absorbs a letter of s2
        else if (diff > 0) {
            if (j < m) return dfs(i, j + 1, diff - 1);
        }
        // s2 is ahead: a wildcard in s2 absorbs a letter of s1
        else {
            if (i < n) return dfs(i + 1, j, diff + 1);
        }

        return false;
    }
};