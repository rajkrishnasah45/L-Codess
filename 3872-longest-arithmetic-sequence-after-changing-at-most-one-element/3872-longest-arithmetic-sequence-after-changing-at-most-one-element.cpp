class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) return n;

        vector<int> left(n, 1), right(n, 1);
        int ans = 1;

        for (int i = 1; i < n; ++i) {
            if (i >= 2 && static_cast<long long>(nums[i]) - nums[i - 1] ==
                              static_cast<long long>(nums[i - 1]) - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
            ans = max(ans, left[i]);
        }

        for (int i = n - 2; i >= 0; --i) {
            if (i + 2 < n && static_cast<long long>(nums[i + 1]) - nums[i] ==
                                 static_cast<long long>(nums[i + 2]) - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }
        for (int i = 0; i < n; ++i) {
            if (i > 0) ans = max(ans, min(n, left[i - 1] + 1));
            if (i + 1 < n) ans = max(ans, min(n, right[i + 1] + 1));
        }
        for (int i = 1; i + 1 < n; ++i) {
            long long span = static_cast<long long>(nums[i + 1]) - nums[i - 1];
            if (span % 2 != 0) continue;

            long long d = span / 2;
            int prev_len = 1;
            if (i >= 2 && static_cast<long long>(nums[i - 1]) - nums[i - 2] == d) {
                prev_len = left[i - 1];
            }

            int next_len = 1;
            if (i + 2 < n && static_cast<long long>(nums[i + 2]) - nums[i + 1] == d) {
                next_len = right[i + 1];
            }

            ans = max(ans, prev_len + 1 + next_len);
        }

 return min(n, ans);
    }
};