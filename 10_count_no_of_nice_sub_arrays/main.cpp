#include <bits/stdc++.h>

using namespace std;

/*
- if we treat even number as 0 and odd number as 1 then we can use same solution
as binary subarrays sum with k
*/

// Approach 1: Prefix Sum + Hash Map
// Time Complexity: O(n) - Single pass through the array with O(1) average hash map lookups.
// Space Complexity: O(n) - Stores up to n + 1 distinct prefix odd-counts in the hash map.
int numberOfSubarrays(const vector<int>& nums, int k) {
    int oddCount = 0;
    int ans = 0;
    unordered_map<int, int> mp;
    mp[0] = 1;

    for (int num : nums) {
        if (num % 2 == 1) oddCount++;
        int noOfOdds = oddCount - k;
        if (mp.find(noOfOdds) != mp.end()) {
            ans += mp[noOfOdds];
        }
        mp[oddCount]++;
    }
    return ans;
}

// Helper: Counts subarrays with at most k odd numbers
// Time Complexity: O(2n) -> O(n) - Both l and r move forward at most n times.
// Space Complexity: O(1) - Only uses constant pointer/counter variables.
int atMostSumK(const vector<int>& nums, int k) {
    if (k < 0) return 0;
    int n = nums.size();
    int l = 0, r = 0;
    int sum = 0;
    int cnt = 0;

    while (r < n) {
        sum += nums[r] % 2;
        while (sum > k) {
            sum -= nums[l] % 2;
            l++;
        }
        cnt += r - l + 1;
        r++;
    }
    return cnt;
}

// Approach 2: Optimal Sliding Window (AtMost(k) - AtMost(k - 1))
// Time Complexity: O(2n) -> O(n) - Calls atMostSumK twice, each running in linear time.
// Space Complexity: O(1) - No extra data structures used.
int numberOfSubarraysOpt(const vector<int>& nums, int k) {
    return atMostSumK(nums, k) - atMostSumK(nums, k - 1);
}

int main() {
    vector<int> nums = {1, 1, 2, 1, 1};
    int k = 3;
    cout << "Prefix Sum + Map: " << numberOfSubarrays(nums, k) << '\n';
    cout << "Sliding Window Opt: " << numberOfSubarraysOpt(nums, k) << '\n';
    return 0;
}