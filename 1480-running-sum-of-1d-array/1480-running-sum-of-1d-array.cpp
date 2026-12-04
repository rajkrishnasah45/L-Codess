class Solution {
public:
    vector<int> runningSum(vector<int>& nums) {
        vector<int> ans;
        ans.reserve(nums.size());

        int currentSum = 0;
        for (int num : nums) {
            currentSum += num;
            ans.push_back(currentSum);

        }
        return ans;
    }
};