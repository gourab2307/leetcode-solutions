class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long totalSum = 0;
        long long leftSum = 0;
        int minDiff = INT_MAX;
        int ans = 0;

        // Calculate total sum
        for (int num : nums) {
            totalSum += num;
        }

        // Calculate average difference at each index
        for (int i = 0; i < n; i++) {
            leftSum += nums[i];

            long long leftAvg = leftSum / (i + 1);

            long long rightSum = totalSum - leftSum;
            long long rightAvg = 0;

            if (i != n - 1) {
                rightAvg = rightSum / (n - i - 1);
            }

            int diff = abs(leftAvg - rightAvg);

            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
};