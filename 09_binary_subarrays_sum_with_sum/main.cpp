#include <bits/stdc++.h>

using namespace std;

int numSubarraysWithSum(vector<int> &nums, int goal) {
    int sum = 0;
    int count = 0;
    unordered_map<int, int> mp;
    mp[0] = 1;
    for (int num : nums) {
        sum += num;
        int prevSum = sum - goal;
        if (mp.find(prevSum) != mp.end()) {
            count += mp[prevSum];
        }
        ++mp[sum];
    }
    return count;
}

/*
Constraint (Non-negative numbers only):- This sliding window approach only works if nums contains
non-negative integers ($\ge 0$) (such as binary arrays of 0s and 1s, like in LeetCode 930).
If nums can contain negative numbers, shrinking the window when sum > goal breaks because adding
a negative number later could bring the sum back down. (For negative numbers, you must use a
Prefix Sum + Hash Map approach instead).

*/
int noOfSubarraysAtMostSumK(vector<int>& nums, int goal) {
    if(goal < 0) return 0;
    int n = nums.size();
    int left = 0, right = 0, count = 0, sum = 0;
    while(right < n) {
        sum += nums[right];
        while(sum > goal) {
            sum -= nums[left];
            ++left;
        }
        count += (right - left  + 1);
        ++right;
    }
    return count;
}

int numSubarraysWithSumKOpt(vector<int>& nums, int goal) {
    return noOfSubarraysAtMostSumK(nums, goal) - noOfSubarraysAtMostSumK(nums, goal - 1);
}

int main() {

    return 0;
}