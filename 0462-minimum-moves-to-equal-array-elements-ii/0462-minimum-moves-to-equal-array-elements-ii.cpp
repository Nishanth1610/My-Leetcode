#include <algorithm>
#include <cstdlib>
#include <vector>

class Solution {
public:
    int minMoves2(std::vector<int>& nums) {
        std::sort(nums.begin(), nums.end());
        const int median = nums[nums.size() / 2];

        long long moves = 0;
        for (int x : nums) {
            moves += std::llabs(static_cast<long long>(x) - median);
        }
        return static_cast<int>(moves);
    }
};