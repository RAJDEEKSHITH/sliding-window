# Handling Negative Numbers in Subarray & Sliding Window Problems (Infosys OA Guide)

## 1. Core Reality Check: Do Negatives Appear in Infosys OAs?

**Yes.** Arrays with negative numbers regularly appear in Infosys coding assessments—especially for **DSE (Digital Specialist Engineer)** and **SP (Specialist Programmer)** roles.

However, the moment negative numbers are allowed in a **variable-size** subarray problem, **a pure two-pointer sliding window stops working** (unless the window size $K$ is **fixed**). Instead, you must switch to one of the standard patterns below depending on what the problem asks.

---

## 2. Master Decision Table: Handling Negative Numbers

| Problem Type | Example Problem | Correct Pattern (Time / Space) | Why Pure Sliding Window Fails |
| :--- | :--- | :--- | :--- |
| **Fixed-size window $K$** (max/min sum of size $K$) | Maximum sum subarray of size $K$ | **Fixed Sliding Window** ($O(n)$ / $O(1)$) | Window size never shrinks/grows dynamically, so negatives don't break anything. |
| **Count subarrays with sum $== K$** (or divisible by $K$) | **LC 560** (*Subarray Sum Equals K*), **LC 974** | **Prefix Sum + Hash Map** ($O(n)$ / $O(n)$) | Shrinking `l` can *increase* the sum if `nums[l] < 0`. |
| **Longest subarray with sum $== K$** | Longest Subarray with Sum $K$ (Striver's classic) | **Prefix Sum + First-Index Map** ($O(n)$ / $O(n)$) | Same reason—store the *earliest* index of each prefix sum to maximize length. |
| **Shortest subarray with sum $\ge K$** | **LC 862** (*Shortest Subarray with Sum at Least K*) | **Prefix Sum + Monotonic Deque** ($O(n)$ / $O(n)$) | Hard-level DSE/SP problem; standard `while (sum >= k)` misses shorter valid windows after negative dips. |
| **Maximum subarray sum** (any length) | **LC 53** (*Maximum Subarray*) | **Kadane's Algorithm** ($O(n)$ / $O(1)$) | Resets running sum to `0` whenever it drops below `0`. |

---

## 3. Must-Know C++ Templates for Negatives in Infosys OA

### Pattern A: Longest Subarray with Sum $== K$ (Positives, Zeros, AND Negatives)

#### Intuition
* Maintain a running `prefixSum`. If `prefixSum - k` appeared at an earlier index `idx`, then the subarray `(idx + 1) ... i` has sum equal to $K$ and length `i - idx`.
* Store **only the first occurrence** of each `prefixSum` in the hash map (`if (firstSeen.find(prefixSum) == firstSeen.end())`) so that `i - firstSeen[needed]` is as large as possible.

```cpp
#include <bits/stdc++.h>
using namespace std;

// Time Complexity: O(n) - Single pass through the array with O(1) average hash map lookups.
// Space Complexity: O(n) - Stores up to n distinct prefix sums in the hash map.
int longestSubarrayWithSumK(const vector<int>& nums, long long k) {
    unordered_map<long long, int> firstSeen;
    long long prefixSum = 0;
    int maxLen = 0;

    for (int i = 0; i < (int)nums.size(); ++i) {
        prefixSum += nums[i];

        // Case 1: Subarray from index 0 to i has sum == k
        if (prefixSum == k) {
            maxLen = max(maxLen, i + 1);
        }

        // Case 2: Subarray from (firstSeen[prefixSum - k] + 1) to i has sum == k
        long long needed = prefixSum - k;
        if (firstSeen.find(needed) != firstSeen.end()) {
            maxLen = max(maxLen, i - firstSeen[needed]);
        }

        // Only record the FIRST index to maximize subarray length (critical when 0s or negatives exist)
        if (firstSeen.find(prefixSum) == firstSeen.end()) {
            firstSeen[prefixSum] = i;
        }
    }
    return maxLen;
}
```

---

### Pattern B: Count Subarrays with Sum $== K$ (LeetCode 560 — Works with Negatives)

#### Intuition
* Instead of storing the *first index* of each `prefixSum`, store the **frequency** (how many times each `prefixSum` has occurred so far).
* Initialize `freq[0] = 1` to account for subarrays starting at index `0` whose sum equals $K$.
* Always use `long long` for `prefixSum` and `count` to prevent overflow on large constraints.

```cpp
#include <bits/stdc++.h>
using namespace std;

// Time Complexity: O(n) - Single pass through the array with O(1) average hash map lookups.
// Space Complexity: O(n) - Stores up to n + 1 distinct prefix sums and their frequencies.
long long countSubarraysWithSumK(const vector<int>& nums, long long k) {
    unordered_map<long long, long long> freq;
    freq[0] = 1; // Base case: empty prefix sum of 0 seen once
    long long prefixSum = 0, count = 0;

    for (int x : nums) {
        prefixSum += x;
        long long needed = prefixSum - k;
        if (freq.find(needed) != freq.end()) {
            count += freq[needed];
        }
        freq[prefixSum]++;
    }
    return count;
}
```

---

### Pattern C: Maximum Subarray Sum (Kadane's Algorithm — LeetCode 53)

#### Intuition
* When finding the maximum sum of any contiguous subarray with negative numbers, carrying a negative running sum forward only hurts future elements—reset `currentSum = 0` whenever it drops below `0`.

```cpp
#include <bits/stdc++.h>
using namespace std;

// Time Complexity: O(n) - Single pass through the array.
// Space Complexity: O(1) - Uses only constant variables.
long long maxSubarraySum(const vector<int>& nums) {
    long long maxSum = LLONG_MIN;
    long long currentSum = 0;

    for (int x : nums) {
        currentSum += x;
        maxSum = max(maxSum, currentSum);
        if (currentSum < 0) {
            currentSum = 0;
        }
    }
    return maxSum;
}
```

---

### Pattern D: Fixed-Size Sliding Window (Works Even With Negatives)

#### Intuition
* When the window length $K$ is **fixed**, you never dynamically shrink or expand based on element values—just slide one element in (`nums[r]`) and one element out (`nums[r - k]`).

```cpp
#include <bits/stdc++.h>
using namespace std;

// Time Complexity: O(n) - Single pass through the array.
// Space Complexity: O(1) - Constant extra space.
long long maxSumFixedWindow(const vector<int>& nums, int k) {
    int n = nums.size();
    if (n < k || k <= 0) return 0;

    long long windowSum = 0;
    for (int i = 0; i < k; ++i) {
        windowSum += nums[i];
    }

    long long maxSum = windowSum;
    for (int r = k; r < n; ++r) {
        windowSum += nums[r] - nums[r - k];
        maxSum = max(maxSum, windowSum);
    }
    return maxSum;
}
```

---

## 4. Quick Rule of Thumb for Exam Day

1. **Is the window length fixed ($K$ given)?**
   * $\rightarrow$ **Fixed Sliding Window** ($O(n)$ time, $O(1)$ space) works even with negative numbers.
2. **Variable window + all elements $\ge 0$ (`0 <= nums[i]`)?**
   * $\rightarrow$ **Two-Pointer Sliding Window** ($O(n)$ time, $O(1)$ space) works because sum/count is strictly monotonic.
3. **Variable window + negative numbers in constraints (`-10^9 <= nums[i] <= 10^9`)?**
   * **Count subarrays with sum $== K$** $\rightarrow$ **Prefix Sum + Frequency Map** (`freq[0] = 1`).
   * **Longest subarray with sum $== K$** $\rightarrow$ **Prefix Sum + First-Index Map** (do not overwrite existing keys).
   * **Maximum subarray sum** $\rightarrow$ **Kadane's Algorithm**.
   * **Shortest subarray with sum $\ge K$** $\rightarrow$ **Prefix Sum + Monotonic Deque** (LC 862).
4. **Modulo / Parity Gotcha with Negatives in C++:**
   * In C++, `-3 % 2` evaluates to `-1` (not `1`). When reducing negative numbers to odd/even parity, always use `abs(x % 2)` or `(x & 1)`.