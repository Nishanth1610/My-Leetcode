#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

class Solution {
public:
    std::vector<std::string> findAllConcatenatedWordsInADict(std::vector<std::string>& words) {
        std::unordered_set<std::string_view> word_set;
        word_set.reserve(words.size());
        for (const auto& word : words) {
            word_set.insert(word);
        }

        std::vector<std::string> result;
        for (const auto& word : words) {
            if (canForm(word, word_set)) {
                result.push_back(word);
            }
        }
        return result;
    }

private:
    bool canForm(std::string_view word, const std::unordered_set<std::string_view>& word_set) const {
        const int n = static_cast<int>(word.size());
        if (n == 0) {
            return false;
        }

        // dp[i] = true if word[0..i) can be segmented into valid words
        std::vector<bool> dp(n + 1, false);
        dp[0] = true;

        for (int i = 1; i <= n; ++i) {
            // Avoid matching the entire word itself as a single piece
            const int start = (i < n) ? 0 : 1;
            for (int j = start; j < i; ++j) {
                if (dp[j] && word_set.contains(word.substr(j, i - j))) {
                    dp[i] = true;
                    break;
                }
            }
        }

        return dp[n];
    }
};