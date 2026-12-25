#include <algorithm>
#include <string>
#include <vector>

class Solution {
public:
    std::string shortestPalindrome(std::string s) {
        int n = static_cast<int>(s.size());
        if (n <= 1) {
            return s;
        }

        std::string rev = s;
        std::reverse(rev.begin(), rev.end());

        std::string combined = s + "#" + rev;
        int m = static_cast<int>(combined.size());
        std::vector<int> lps(m, 0);

        for (int i = 1; i < m; ++i) {
            int len = lps[i - 1];
            while (len > 0 && combined[i] != combined[len]) {
                len = lps[len - 1];
            }
            if (combined[i] == combined[len]) {
                ++len;
            }
            lps[i] = len;
        }

        int pal_prefix_len = lps.back();
        std::string suffix_to_prepend = rev.substr(0, n - pal_prefix_len);
        return suffix_to_prepend + s;
    }
};