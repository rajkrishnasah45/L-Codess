class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = static_cast<int>(lights.size());
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                diff[l] += 1;
                diff[r + 1] -= 1;
            }
        }

        int ans = 0;
        int cur = 0;
        int reach = -1; 
        for (int i = 0; i < n; ++i) {
            cur += diff[i];
            if (cur > 0 || i <= reach) {
                continue;
            }
            int pos = min(n - 1, i + 1);
            ans += 1;
            reach = min(n - 1, pos + 1);
        }

        return ans;
    }
};