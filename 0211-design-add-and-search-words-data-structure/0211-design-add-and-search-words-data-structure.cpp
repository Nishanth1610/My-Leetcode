#include <array>
#include <string>

class WordDictionary {
private:
    struct TrieNode {
        std::array<TrieNode*, 26> children{};
        bool is_end = false;
    };

    TrieNode* root;

    bool dfs(const std::string& word, int index, TrieNode* node) const {
        if (node == nullptr) {
            return false;
        }
        if (index == static_cast<int>(word.size())) {
            return node->is_end;
        }

        char ch = word[index];
        if (ch == '.') {
            for (TrieNode* child : node->children) {
                if (child != nullptr && dfs(word, index + 1, child)) {
                    return true;
                }
            }
            return false;
        }

        int idx = ch - 'a';
        return dfs(word, index + 1, node->children[idx]);
    }

    void clear(TrieNode* node) {
        if (node == nullptr) {
            return;
        }
        for (TrieNode* child : node->children) {
            clear(child);
        }
        delete node;
    }

public:
    WordDictionary() : root(new TrieNode()) {}

    ~WordDictionary() {
        clear(root);
    }

    WordDictionary(const WordDictionary&) = delete;
    WordDictionary& operator=(const WordDictionary&) = delete;

    void addWord(const std::string& word) {
        TrieNode* node = root;
        for (char ch : word) {
            int idx = ch - 'a';
            if (node->children[idx] == nullptr) {
                node->children[idx] = new TrieNode();
            }
            node = node->children[idx];
        }
        node->is_end = true;
    }

    bool search(const std::string& word) const {
        return dfs(word, 0, root);
    }
};