#include <array>
#include <string>
#include <vector>

class Solution {
private:
    struct TrieNode {
        std::array<TrieNode*, 26> children{};
        std::string word;
        int child_count = 0;
    };

    void insert(TrieNode* root, const std::string& w) {
        TrieNode* node = root;
        for (char ch : w) {
            int idx = ch - 'a';
            if (node->children[idx] == nullptr) {
                node->children[idx] = new TrieNode();
                ++node->child_count;
            }
            node = node->children[idx];
        }
        node->word = w;
    }

    void dfs(std::vector<std::vector<char>>& board, int r, int c,
             TrieNode* parent, std::vector<std::string>& result) {
        char ch = board[r][c];
        if (ch == '#') {
            return;
        }

        int idx = ch - 'a';
        TrieNode* curr = parent->children[idx];
        if (curr == nullptr) {
            return;
        }

        if (!curr->word.empty()) {
            result.push_back(curr->word);
            curr->word.clear(); // Deduplicate matches
        }

        board[r][c] = '#';

        static constexpr int dr[4] = {-1, 1, 0, 0};
        static constexpr int dc[4] = {0, 0, -1, 1};
        int m = static_cast<int>(board.size());
        int n = static_cast<int>(board[0].size());

        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && board[nr][nc] != '#') {
                dfs(board, nr, nc, curr, result);
            }
        }

        board[r][c] = ch;

        // Prune dead-end Trie branches
        if (curr->child_count == 0 && curr->word.empty()) {
            delete curr;
            parent->children[idx] = nullptr;
            --parent->child_count;
        }
    }

    void clearTrie(TrieNode* node) {
        if (node == nullptr) {
            return;
        }
        for (TrieNode* child : node->children) {
            clearTrie(child);
        }
        delete node;
    }

public:
    std::vector<std::string> findWords(std::vector<std::vector<char>>& board,
                                       std::vector<std::string>& words) {
        TrieNode* root = new TrieNode();
        for (const std::string& w : words) {
            insert(root, w);
        }

        std::vector<std::string> result;
        int m = static_cast<int>(board.size());
        int n = static_cast<int>(board[0].size());

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                dfs(board, r, c, root, result);
            }
        }

        clearTrie(root);
        return result;
    }
};