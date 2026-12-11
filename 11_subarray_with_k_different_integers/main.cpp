#include <bits/stdc++.h>

using namespace std;

// Brute Force Solution
// TC: O(N^2) — outer loop runs N times; inner loop runs up to N times (e.g., when k == N or all elements are identical)
// SC: O(K) — unordered_set stores at most (k + 1) distinct elements due to the early break; O(N) in worst case when k == N
int subarraysWithKDistinctBrute(vector<int>& nums, int k) {
    int n = nums.size();
    int count = 0;
    for (int i = 0; i < n; ++i) {
        unordered_set<int> st;
        for (int j = i; j < n; ++j) {
            st.insert(nums[j]);
            if (st.size() == k) {
                ++count;
            }
            else if (st.size() > k) break;
        }
    }
    return count;    
}

// Helper for Optimal Solution
// TC: O(2N) = O(N) expected — 'right' moves N times and 'left' moves at most N times total
// SC: O(K) — unordered_map holds at most (k + 1) keys at any moment; O(N) in worst case when k == N
int atMostK(vector<int>& nums, int k) {
    if (k < 0) return 0;
    unordered_map<int, int> hash;
    int left = 0, count = 0;
    for (int right = 0; right < nums.size(); ++right) {
        ++hash[nums[right]];
        while (hash.size() > k) {
            if (--hash[nums[left]] == 0) {
                hash.erase(nums[left]);
            }
            ++left;
        }
        count += (right - left + 1);
    }
    return count;
}

// Optimal Solution (2-Pass Sliding Window)
// TC: O(2N) + O(2N) = O(4N) -> O(N) expected
// SC: O(K) auxiliary space (O(N) worst case when k == N)
int subarraysWithKDistinctOptimal(vector<int>& nums, int k) {
    return atMostK(nums, k) - atMostK(nums, k - 1);
}

int main() {
    vector<int> nums = {1, 2, 1, 2, 3};
    cout << subarraysWithKDistinctBrute(nums, 2) << "\n";
    cout << subarraysWithKDistinctOptimal(nums, 2) << "\n";
    return 0;
}