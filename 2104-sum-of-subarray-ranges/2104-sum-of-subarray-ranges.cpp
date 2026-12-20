class Solution {
public:
    long long findGaps(const vector<int>& nums, int end, int smallest, int biggest) {
        if (end == nums.size()) {
            return 0;
        }

        // Update smallest and biggest with the new number
        smallest = min(smallest, nums[end]);
        biggest = max(biggest, nums[end]);

        // Gap for the current group
        long long gap = (long long)biggest - smallest;

        // Add this gap to the gaps of the bigger groups to the right
        return gap + findGaps(nums, end + 1, smallest, biggest);
    }

public:
    long long subArrayRanges(vector<int>& nums) {
        long long total = 0;

        // Give every number a turn to be the start of a group
        for (int start = 0; start < nums.size(); ++start) {
            total += findGaps(nums, start, nums[start], nums[start]);
        }

        return total;
    }
};