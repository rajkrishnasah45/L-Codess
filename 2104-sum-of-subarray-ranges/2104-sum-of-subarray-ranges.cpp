class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        long long sumMax = 0;
        long long sumMin = 0;
        vector<int> st;
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.back()] <= nums[i])) {
                int mid = st.back();
                st.pop_back();
                int left = st.empty() ? -1 : st.back();
                int right = i;
                long long count = static_cast<long long>(mid - left) * (right - mid);
                sumMax += static_cast<long long>(nums[mid]) * count;
            }
            st.push_back(i);
        }

        st.clear();
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.back()] >= nums[i])) {
                int mid = st.back();
                st.pop_back();
                int left = st.empty() ? -1 : st.back();
                int right = i;
                long long count = static_cast<long long>(mid - left) * (right - mid);
                sumMin += static_cast<long long>(nums[mid]) * count;
            }
            st.push_back(i);
        }

return sumMax - sumMin;
    }
};