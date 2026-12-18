class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<long long> prefixNums(n + 1, 0);
        vector<long long> prefixCost(n + 1, 0);
        vector<long long> dp(n + 1, LLONG_MAX);

        for (int i = 0; i < n; i++) {
            prefixNums[i + 1] = prefixNums[i] + nums[i];
            prefixCost[i + 1] = prefixCost[i] + cost[i];
        }

        dp[0] = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) {
                long long current = dp[j]
                    + prefixNums[i] * (prefixCost[i] - prefixCost[j])
                    + 1LL * k * (prefixCost[n] - prefixCost[j]);

                dp[i] = min(dp[i], current);
            }
        }

        return dp[n];
    }
};