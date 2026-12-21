#include <string>
#include <unordered_set>

using namespace std;

class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n = static_cast<int>(s1.size());
  int m = static_cast<int>(s2.size());
        unordered_set<long long> visited;

        auto dfs = [&](auto& self, int i, int j, int diff) -> bool {
            if (i == n && j == m) {
                return diff == 0;
            }
            long long key = (static_cast<long long>(i) << 24) |
                            (static_cast<long long>(j) << 14) |
                            static_cast<long long>(diff + 1000);
            if (visited.count(key)) {
                return false;
            }

            if (i < n && isdigit(static_cast<unsigned char>(s1[i]))) {
                int val = 0;
                for (int k = i; k < n && k < i + 3 && isdigit(static_cast<unsigned char>(s1[k])); ++k) {
                    val = val * 10 + (s1[k] - '0');
                    if (self(self, k + 1, j, diff + val)) {
                        return true;
                    }
                }
     visited.insert(key);
                return false;
            }

            if (j < m && isdigit(static_cast<unsigned char>(s2[j]))) {
                int val = 0;
                for (int k = j; k < m && k < j + 3 && isdigit(static_cast<unsigned char>(s2[k])); ++k) {
                    val = val * 10 + (s2[k] - '0');
                    if (self(self, i, k + 1, diff - val)) {
                        return true;
                    }
                }
                visited.insert(key);
                return false;
            }

            if (diff > 0) {
                if (j == m) {
                    visited.insert(key);
                    return false;
                }
                bool ok = self(self, i, j + 1, diff - 1);
                if (!ok) visited.insert(key);
                return ok;
            }

     if (diff < 0) {
                if (i == n) {
                    visited.insert(key);
                    return false;
                }
                bool ok = self(self, i + 1, j, diff + 1);
                if (!ok) visited.insert(key);
                return ok;
            }

            if (i == n || j == m || s1[i] != s2[j]) {
                visited.insert(key);
                return false;
            }

            bool ok = self(self, i + 1, j + 1, 0);
            if (!ok) visited.insert(key);
            return ok;
        };

        return dfs(dfs, 0, 0, 0);
    }
};