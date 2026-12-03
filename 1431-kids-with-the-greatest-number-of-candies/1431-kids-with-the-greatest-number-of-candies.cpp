class Solution {
public:
    vector<bool> kidsWithCandies(vector<int>& candies, int extraCandies) {
        int maxCandies = 0;
        for (int c : candies) {
            maxCandies = max(maxCandies, c);
        }
        vector<bool> result;
        result.reserve(candies.size());

        for (int c : candies) {
            result.push_back(c + extraCandies >= maxCandies);
        }
        return result;
    }
};