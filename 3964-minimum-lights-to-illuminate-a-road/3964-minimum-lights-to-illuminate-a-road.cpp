class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; i++) {
            int v = lights[i];
            if (v > 0) {
                int left = max(0, i - v);
                int right = (int)min<long long>(n - 1, (long long)i + v);
                diff[left]++;
                diff[right + 1]--;
            }
        }

        int active = 0, dark = 0, result = 0;
        for (int i = 0; i < n; i++) {
            active += diff[i];
            if (active == 0) {
                dark++;
            } else {
                result += (dark + 2) / 3;
                dark = 0;
            }
        }
        result += (dark + 2) / 3;   

        return result;
    }
};