#include <vector>
#include <cmath>
#include <climits>
using namespace std;
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        long long totalSum = 0;
        for (int num : nums) {
            totalSum += num;
        }

        long long leftSum = 0;
        long long minDiff = LLONG_MAX;
        int bestIndex = 0;

        for (int i = 0; i < n; ++i) {
            leftSum += nums[i];
            long long rightSum = totalSum - leftSum;

            long long leftAvg = leftSum / (i + 1);
            int rightCount = n - i - 1;
            long long rightAvg = (rightCount == 0) ? 0 : (rightSum / rightCount);

            long long diff = llabs(leftAvg - rightAvg);
            if (diff < minDiff) {
                minDiff = diff;
                bestIndex = i;
                if (minDiff == 0) {
                    return bestIndex;
                }
            }
        }

        return bestIndex;
    }
};