# Subarray Counting Patterns: Sliding Window (`atMost`) vs. Prefix HashMap

## 1. Core Intuition & Observations

When asked to **count the number of subarrays where `[metric] == K`**, standard two-pointer sliding windows fail directly because of **pointer ambiguity**:
* If you shrink `left` as soon as `metric == K`, you miss longer valid subarrays starting at the same `left`.
* If you keep `left` fixed and only do `++count`, you miss shorter valid subarrays inside `[left, right]` that also end at `right`.

### The `atMost(K) - atMost(K - 1)` Trick
For discrete integer metrics, counting **exact** matches is equivalent to:
$$\text{Exactly}(K) = \text{AtMost}(K) - \text{AtMost}(K - 1)$$

### Why `count += (right - left + 1)` Works
In an `atMost(K)` window `[left, right]`:
* Once the `while` loop shrinks `left` enough so that `[left, right]` satisfies `metric <= K`, **every inner subarray ending at `right`** is also guaranteed to satisfy `metric <= K`:
  * `nums[left ... right]`
  * `nums[left + 1 ... right]`
  * ...
  * `nums[right ... right]`
* The total number of valid starting indices from `left` to `right` inclusive is `right - left + 1`.
* Summing this across every `right` from `0` to `n - 1` counts all valid subarrays grouped by their **ending index** in $O(n)$ time.

---

## 2. The Golden Rule: Monotonicity Check

Before using the `atMost(K) - atMost(K - 1)` template, ask:
> **"If `[left, right]` has `metric <= K`, is EVERY smaller subarray `[i, right]` (`left <= i <= right`) guaranteed to have `metric <= K`?"**

| Metric / Problem Type | Monotonic? | Use `atMost(K) - atMost(K-1)`? | Alternative / Required Pattern |
| :--- | :---: | :---: | :--- |
| Distinct elements `== K` | **Yes** | **Yes** ($O(n)$ time, $O(k)$ space) | 3-Pointer Sliding Window |
| Subarray sum `== K` (`nums[i] >= 0`) | **Yes** | **Yes** ($O(n)$ time, $O(1)$ space) | Prefix Sum + HashMap |
| Subarray sum `== K` (with negatives) | **No** | **No** (shrinking `left` breaks) | **Prefix Sum + HashMap** |
| Count of odd/specific items `== K` | **Yes** | **Yes** ($O(n)$ time, $O(1)$ space) | Prefix Sum + HashMap |
| Subarray XOR `== K` | **No** | **No** (`a ^ b` can decrease) | **Prefix XOR + HashMap** |
| Subarray average `== K` | **No** | **No** (shrinking can raise avg) | **Transform `nums[i] - K`, Prefix Sum** |
| `max - min <= K` | **Yes** | **Yes** (single `atMost` call) | **Sliding Window + 2 Monotonic Deques** |

### Why Negatives Break `atMost`
Negative numbers destroy monotonicity:
* Adding a negative number on the right can **decrease** the sum.
* Removing a negative number on the left can **increase** the sum.
* If `sum > goal` causes `left` to move forward, you permanently discard elements that could have been balanced out by a negative number appearing later at `right`.

---

## 3. Common Pitfalls in C++

1. **Forgetting `hash.erase()` on zero frequency:**
   Decrementing `hash[nums[left]]--` to `0` keeps the key in `unordered_map`, so `hash.size()` never shrinks and `left` goes out of bounds.
   ```cpp
   if (--hash[nums[left]] == 0) {
       hash.erase(nums[left]);
   }
   ```
2. **Missing `k < 0` guard:**
   When calling `atMost(k - 1)` for `k = 0`, `k - 1` becomes `-1`. Always add `if (k < 0) return 0;` at the top of `atMost`.
3. **Integer Overflow on `sum`:**
   Use `long long` for running sums when array elements can be large (up to $10^9$).

---

## 4. Reusable Code Templates (C++)

### Template A: `atMost(K) - atMost(K - 1)` (Monotonic Sliding Window)
*Use when adding elements never decreases the metric.*

#### Example 1: Subarrays with K Different Integers (LeetCode 992)
```cpp
class Solution {
    int atMostK(vector<int>& nums, int k) {
        if (k < 0) return 0;
        unordered_map<int, int> freq;
        int left = 0, count = 0;

        for (int right = 0; right < nums.size(); ++right) {
            ++freq[nums[right]];

            while (freq.size() > k) {
                if (--freq[nums[left]] == 0) {
                    freq.erase(nums[left]);
                }
                ++left;
            }

            count += (right - left + 1);
        }
        return count;
    }

public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        return atMostK(nums, k) - atMostK(nums, k - 1);
    }
};
```

#### Example 2: Binary Subarrays With Sum / Non-Negative Sum == Goal (LeetCode 930)
```cpp
class Solution {
    int atMostSum(vector<int>& nums, int goal) {
        if (goal < 0) return 0;
        int left = 0, count = 0;
        long long sum = 0;

        for (int right = 0; right < nums.size(); ++right) {
            sum += nums[right];

            while (sum > goal) {
                sum -= nums[left];
                ++left;
            }

            count += (right - left + 1);
        }
        return count;
    }

public:
    int numSubarraysWithSum(vector<int>& nums, int goal) {
        return atMostSum(nums, goal) - atMostSum(nums, goal - 1);
    }
};
```

#### Example 3: Count Number of Nice Subarrays — K Odd Numbers (LeetCode 1248)
```cpp
class Solution {
    int atMostOdd(vector<int>& nums, int k) {
        if (k < 0) return 0;
        int left = 0, count = 0, oddCount = 0;

        for (int right = 0; right < nums.size(); ++right) {
            oddCount += (nums[right] % 2);

            while (oddCount > k) {
                oddCount -= (nums[left] % 2);
                ++left;
            }

            count += (right - left + 1);
        }
        return count;
    }

public:
    int numberOfSubarrays(vector<int>& nums, int k) {
        return atMostOdd(nums, k) - atMostOdd(nums, k - 1);
    }
};
```

---

### Template B: Single-Pass 3-Pointer Sliding Window (Alternative for Exact K Distinct)
*Avoids running two passes by maintaining two left pointers: `left_far` (earliest valid start) and `left_near` (latest valid start).*

```cpp
int subarraysWithKDistinctOnePass(vector<int>& nums, int k) {
    unordered_map<int, int> freq;
    int left_far = 0, left_near = 0, count = 0;

    for (int right = 0; right < nums.size(); ++right) {
        ++freq[nums[right]];

        // Too many distinct elements: drop from left_near and reset left_far
        while (freq.size() > k) {
            if (--freq[nums[left_near]] == 0) {
                freq.erase(nums[left_near]);
            }
            ++left_near;
            left_far = left_near;
        }

        // Shrink left_near until nums[left_near] has frequency 1 in the window
        while (freq[nums[left_near]] > 1) {
            --freq[nums[left_near]];
            ++left_near;
        }

        if (freq.size() == k) {
            count += (left_near - left_far + 1);
        }
    }
    return count;
}
```

---

### Template C: Prefix Sum + HashMap (Non-Monotonic / Negative Numbers)
*Use whenever negative numbers are present or the metric is non-monotonic (LeetCode 560).*

```cpp
int subarraySum(vector<int>& nums, int k) {
    unordered_map<long long, int> prefixCount;
    prefixCount[0] = 1; // Base case: empty prefix sum of 0

    long long currentSum = 0;
    int count = 0;

    for (int num : nums) {
        currentSum += num;
        long long needed = currentSum - k;

        if (prefixCount.count(needed)) {
            count += prefixCount[needed];
        }

        ++prefixCount[currentSum];
    }
    return count;
}
```

---

## 5. Quick Decision Cheatsheet

1. **Does the problem ask for `== K` subarrays?**
   * **Yes** $\rightarrow$ Check if numbers can be negative or if the metric can go both up and down.
2. **Are numbers negative (or metric non-monotonic like XOR)?**
   * **Yes** $\rightarrow$ Use **Template C (Prefix + HashMap)**.
   * **No** $\rightarrow$ Use **Template A (`atMost(k) - atMost(k - 1)`)**.
3. **Does the problem ask for `<= K` or `< K` directly (with non-negative/monotonic values)?**
   * **Yes** $\rightarrow$ Just call `atMost(k)` (or `atMost(k - 1)` for `< K`) once—no subtraction needed.