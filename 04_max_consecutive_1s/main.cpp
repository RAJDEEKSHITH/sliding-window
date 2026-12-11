#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

// this is only consecutive ones with no constraint on zeros
int findMaxConsecutiveOnes(vector<int>& nums) {
        int n = nums.size();
        int l = 0, r = 0;
        int mx = 0;
        while(r < n) {
            if(nums[r] == 0) {
                l = r  + 1;
            }
            mx = max(r - l + 1, mx);
            r++;
        }
        return mx;
}
    
// 1. Brute Force: Check all valid subarrays starting at each index
// Time: O(N^2) | Space: O(1)
int longestOnesBrute(const vector<int>& nums, int k) {
    int n =nums.size();
    int maxLength = 0;

    for (int left = 0; left < n; ++left) {
        int zeroCount = 0;
        for (int right = left; right < n; ++right) {
            if (nums[right] == 0) {
                ++zeroCount;
            }
            if (zeroCount > k) {
                break;
            }
            maxLength = max(maxLength, right - left + 1);
        }
    }

    return maxLength;
}

// 2. Sliding Window (Standard Template): Shrinks until window is valid
// Time: O(2N) -> O(N) | Space: O(1)
int longestOnesSlidingWindow(const vector<int>& nums, int k) {
    int n =nums.size();
    int maxLength = 0;
    int zeroCount = 0;
    int left = 0;

    for (int right = 0; right < n; ++right) {
        if (nums[right] == 0) {
            ++zeroCount;
        }

        while (zeroCount > k) {
            if (nums[left] == 0) {
                --zeroCount;
            }
            ++left;
        }

        maxLength = max(maxLength, right - left + 1);
    }

    return maxLength;
}

// 3. Sliding Window (Non-Shrinking): Slides max window forward in single pass
// Time: O(N) | Space: O(1)
int longestOnesOptimal(const vector<int>& nums, int k) {
    int n = nums.size();
    int maxLength = 0;
    int zeroCount = 0;
    int left = 0;

    for (int right = 0; right < n; ++right) {
        if (nums[right] == 0) {
            ++zeroCount;
        }

        if (zeroCount > k) {
            if (nums[left] == 0) {
                --zeroCount;
            }
            ++left;
        }

        if (zeroCount <= k) {
            maxLength = max(maxLength, right - left + 1);
        }
    }

    return maxLength;
}

int main() {
    vector<int> nums = {1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0};
    int k = 2;

    cout << "Brute:          " << longestOnesBrute(nums, k) << '\n';
    cout << "Sliding Window: " << longestOnesSlidingWindow(nums, k) << '\n';
    cout << "Optimal:        " << longestOnesOptimal(nums, k) << '\n';

    return 0;
}