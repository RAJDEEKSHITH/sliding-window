# Sliding Window Counting Patterns & Templates (Infosys Exam Cheat Sheet)

## 1. Core Intuition

Sliding window counting works **only** when the window condition is **monotonic** (one-directional):

1. **AT MOST $K$:** Shrinking the window (`l++`) fixes an invalid window and keeps a valid window valid.
2. **AT LEAST $K$:** Expanding the window (`r++`) preserves a valid window.
3. **EXACTLY $K$:** **Not monotonic directly!** Convert it using subtraction:
   $$\text{Exact}(K) = \text{AtMost}(K) - \text{AtMost}(K - 1)$$
   *(Alternatively: $\text{AtLeast}(K) - \text{AtLeast}(K + 1)$)*

---

## 2. Constraint Check: Sliding Window vs. Prefix Sum + Hash Map

Always check the array constraints **before** writing code:

* **All elements $\ge 0$ (non-negative integers, binary arrays, character frequencies, products $\ge 1$):**
  * **Use Sliding Window** — $O(N)$ Time, $O(1)$ or $O(K)$ Space.
  * *Why:* Adding an element never decreases the sum/count, and removing one never increases it.
* **Array contains NEGATIVE numbers (e.g., `[-2, 1, -3, 4]` with target sum $K$):**
  * **DO NOT use Sliding Window!** Shrinking `l` can *increase* the sum, breaking monotonicity.
  * **Use Prefix Sum + `unordered_map`** — $O(N)$ Time, $O(N)$ Space (e.g., LeetCode 560).
* **Integer Overflow Warning:**
  * The maximum number of subarrays in an array of length $N$ is $\frac{N(N+1)}{2}$.
  * For $N = 10^5$, this reaches $\approx 5 \times 10^9$, which overflows a 32-bit `int`. Always use `long long` for `ans` and running sums/products.

---

## 3. Quick Decision Table

| Pattern | Shrink `l` While... | Formula to Add | Why This Formula Works |
| :--- | :--- | :--- | :--- |
| **AT MOST $K$** | Window is **INVALID** | `ans += (r - l + 1)` | Counts all valid subarrays **ending at `r`**: `[l..r]`, `[l+1..r]`, ..., `[r..r]` |
| **AT LEAST $K$** | Window is **VALID** | `ans += (n - r)` | Counts all valid extensions **starting at `l`**: `[l..r]`, `[l..r+1]`, ..., `[l..n-1]` |
| **EXACTLY $K$** | Use `atMost` helper | `atMost(K) - atMost(K - 1)` | Subtracts subarrays with $\le K-1$ from subarrays with $\le K$ |

---

## 4. Pattern 1: "AT MOST $K$" (Maximum Limit Not Exceeded)

### Intuition
* Once `[l..r]` satisfies the limit (e.g., `sum <= K`, `distinct <= K`, `product < K`), **every smaller sub-window inside it ending at `r`** (`[l..r]` down to `[r..r]`) is also valid.
* There are `(r - l + 1)` such subarrays ending at index `r`.
* **Edge Case:** Always guard `if (k < 0) return 0;` because `atMost(k - 1)` passes `-1` when `k == 0`.

### Classic Problems
* **LC 713:** *Subarray Product Less Than K* (`nums[i] >= 1`)
* Number of substrings with at most $K$ distinct characters

### C++ Template
```cpp
// Time Complexity: O(N) - Each element enters and leaves the window at most once.
// Space Complexity: O(1) - Or O(K) if using a frequency map.
long long countAtMost(const vector<int>& nums, int k) {
    if (k < 0) return 0; // Essential guard when called as atMost(k - 1) for k = 0

    int n = nums.size();
    int l = 0;
    long long ans = 0;
    long long windowSum = 0; // Or unordered_map<int, int> freq / zeroCount

    for (int r = 0; r < n; ++r) {
        windowSum += nums[r]; // 1. Expand window with nums[r]

        // 2. Shrink from left while INVALID
        while (windowSum > k) {
            windowSum -= nums[l];
            l++;
        }

        // 3. Window [l..r] is valid -> add all subarrays ending at r
        ans += (r - l + 1);
    }
    return ans;
}
```

---

## 5. Pattern 2: "EXACTLY $K$" (Via `AtMost` Subtraction)

### Intuition
* You cannot count `== K` directly in a single pass because shrinking `l` might keep the count at $K$, drop it below $K$, or leave it above $K$.
* Instead, compute `atMost(k) - atMost(k - 1)`.

### Classic Problems
* **LC 930:** *Binary Subarrays With Sum* (`== goal`)
* **LC 1248:** *Count Number of Nice Subarrays* (exact $K$ odd numbers $\rightarrow$ treat odd as `1`, even as `0`)
* **LC 992:** *Subarrays with K Different Integers*

### C++ Template
```cpp
// Time Complexity: O(2N) -> O(N)
// Space Complexity: O(K) - Map stores at most K + 1 distinct keys.
int subarraysWithKDistinct(const vector<int>& nums, int k) {
    auto atMost = [&](int limit) -> int {
        if (limit < 0) return 0;

        int n = nums.size();
        int l = 0, ans = 0;
        unordered_map<int, int> freq;

        for (int r = 0; r < n; ++r) {
            freq[nums[r]]++;

            while ((int)freq.size() > limit) {
                freq[nums[l]]--;
                if (freq[nums[l]] == 0) {
                    freq.erase(nums[l]);
                }
                l++;
            }

            ans += (r - l + 1);
        }
        return ans;
    };

    return atMost(k) - atMost(k - 1);
}
```

---

## 6. Pattern 3: "AT LEAST $K$" (Minimum Requirement Met)

### Intuition
* Once `[l..r]` satisfies the minimum requirement (e.g., contains all 3 characters, max element appears $\ge K$ times, sum $\ge K$), **making the window bigger** by extending `r` to `r+1, r+2, ..., n-1` keeps it valid!
* Therefore, for the current `l`, there are `(n - r)` valid subarrays starting at `l`.
* Shrink `l` inside a `while` loop **for as long as the window stays valid**, adding `(n - r)` for each valid `l`.

### Classic Problems
* **LC 1358:** *Number of Substrings Containing All Three Characters*
* **LC 2962:** *Count Subarrays Where Max Element Appears at Least K Times*
* **LC 2799:** *Count Complete Subarrays in an Array*

### C++ Template
```cpp
// Time Complexity: O(N) - Both l and r move forward at most n times.
// Space Complexity: O(1) - Or O(K) if tracking distinct frequencies.
long long countAtLeast(const vector<int>& nums, int k) {
    int n = nums.size();
    int l = 0;
    long long ans = 0;
    long long windowSum = 0; // Or distinct count / frequency tracker

    for (int r = 0; r < n; ++r) {
        windowSum += nums[r]; // 1. Expand window with nums[r]

        // 2. Shrink while VALID; each valid `l` pairs with all ends [r .. n-1]
        while (windowSum >= k) {
            ans += (n - r);
            windowSum -= nums[l];
            l++;
        }
    }
    return ans;
}
```

---

## 7. 5-Step Exam Solving Checklist (Infosys DSE / SP / SE)

1. **Length vs. Count?**
   * **Max/Min Length:** Track `maxLen = max(maxLen, r - l + 1)` or `minLen = min(minLen, r - l + 1)`.
   * **Count of Subarrays:** Use `r - l + 1` (At Most) or `n - r` (At Least).
2. **Check for Negative Numbers:**
   * Non-negative only $\rightarrow$ **Sliding Window**.
   * Negatives present $\rightarrow$ **Prefix Sum + Hash Map**.
3. **Match the Problem Wording:**
   * *"at most / less than / no more than"* $\rightarrow$ **Pattern 1** (`r - l + 1`)
   * *"exactly / equal to"* $\rightarrow$ **Pattern 2** (`atMost(k) - atMost(k - 1)`)
   * *"at least / greater than or equal to"* $\rightarrow$ **Pattern 3** (`n - r`)
4. **Guard `k == 0` (and `k <= 1` for products):**
   * Always include `if (limit < 0) return 0;` in `atMost` helpers.
   * For product $< K$ with elements $\ge 1$, return `0` if `k <= 1`.
5. **Prevent Overflow:**
   * Use `long long` for running sums, products, and subarray counts.