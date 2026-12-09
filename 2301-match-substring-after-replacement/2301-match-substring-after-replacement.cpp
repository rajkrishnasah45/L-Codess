class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool canMap[128][128] = {false};

        for (const auto& rule : mappings) {
            unsigned char oldChar = rule[0];
            unsigned char newChar = rule[1];
            canMap[oldChar][newChar] = true;
        }

        int n = static_cast<int>(s.size());
        int m = static_cast<int>(sub.size());

        for (int i = 0; i <= n - m; ++i) {
            bool matched = true;
            for (int j = 0; j < m; ++j) {
                unsigned char a = sub[j];
                unsigned char b = s[i + j];
                if (a != b && !canMap[a][b]) {
                    matched = false;
                    break;
                }
            }
            if (matched) {
                return true;
            }
        }

        return false;
    }
};