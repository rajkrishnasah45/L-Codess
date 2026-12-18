#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());

        vector<long long> prefNums(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefNums[i + 1] = prefNums[i] + nums[i];
        }

        vector<long long> suffCost(n + 1, 0);
        for (int i = n - 1; i >= 0; --i) {
            suffCost[i] = suffCost[i + 1] + cost[i];
        }

        vector<long long> dp(n + 1, 0);
        dp[n] = 0;

        for (int i = n - 1; i >= 0; --i) {
            long long best = LLONG_MAX;
            for (int r = i; r < n; ++r) {
                long long segCost = suffCost[i] - suffCost[r + 1];
                long long cur = prefNums[r + 1] * segCost
                              + static_cast<long long>(k) * suffCost[i]
                              + dp[r + 1];
                if (cur < best) {
                    best = cur;
                }
            }
            dp[i] = best;
        }

        return dp[0];
    }
};