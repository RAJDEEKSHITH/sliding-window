
# 🪟 Sliding Window & Two Pointers — Generalized Patterns

## 🔍 Recognizing the Same Problem in Disguise

Your observation is spot on: **LeetCode 3 (Longest Substring Without Repeating Characters)**, **LeetCode 1004 (Max Consecutive Ones III)**, and **LeetCode 904 (Fruit Into Baskets)** are literally the exact same problem in disguise:

- **LC 3:** Longest subarray with at most **1** occurrence of each char.
- **LC 1004:** Longest subarray with at most **$K$** zeros.
- **LC 904:** Longest subarray with at most **2** distinct numbers.

---

## 🧠 The 4 Generalized Patterns of Sliding Window & Two Pointers

Almost every Sliding Window / Two Pointer problem falls into one of **4 templates**. Once you recognize which bucket a problem belongs to, the code writes itself:

### 1️⃣ Pattern 1: Fixed-Size Window

- **🔎 Clue:** *"Subarray/substring of exact size $K$..."* (e.g., max sum of subarray of size $K$, first negative in every window of size $K$).
- **📌 Rule:** Expand `right`. Once `right - left + 1 == K`, record the answer, remove `arr[left]`, and do `++left`.

### 2️⃣ Pattern 2: Variable Window — **Longest** Subarray (`At Most K` Condition)

- **🔎 Clue:** *"Longest subarray/substring where [some monotonic condition holds]..."* (like LC 3, 1004, 904, 424).
- **💡 Why `if` works instead of `while`:** Because we only care about beating `maxLen`, once we find a valid window of size $L$, we **never need to test windows smaller than $L$**. Shifting `left` once (`if (invalid)`) keeps the window locked at size $L$ until a larger valid window is found.
- **📌 Rule:** Use `while (invalid)` as your safe default ($O(2N)$), or `if (invalid)` ($O(N)$) strictly when asking for **maximum** length.

### 3️⃣ Pattern 3: Variable Window — **Shortest** Subarray (`At Least K` Condition)

- **🔎 Clue:** *"Smallest/minimum length subarray with sum $\ge S$"* or *"Minimum Window Substring"* (LC 209, LC 76).
- **⚠️ Critical Rule:** **You MUST use `while (valid)` here—NEVER `if`.**
  - **Why?** In "Longest" problems, you shrink while *invalid* to restore validity. In "Shortest" problems, you shrink while *valid* to squeeze out unnecessary elements from the left and minimize the length.

### 4️⃣ Pattern 4: Exact Count (`Exactly K`)

- **🔎 Clue:** *"Number of subarrays with **exactly** $K$ odd numbers / distinct elements / sum $= K$"* (LC 930, LC 992, LC 1248).
- **❓ Why normal sliding window fails directly:** When a window is invalid, shrinking `left` once might make it valid, and shrinking `left` again might *keep* it valid—a single window misses intermediate valid subarrays.
- **💡 The Universal Trick:**

  $$\text{Count}(\text{Exactly } K) = \text{Count}(\text{At Most } K) - \text{Count}(\text{At Most } K - 1)$$

  - **How do you count "At Most $K$"?** Run Pattern 2 (with `while (invalid)`), and at every `right`, add **`right - left + 1`** to `totalCount` (because if `[left ... right]` is valid, all `right - left + 1` subarrays ending at `right` are also valid!).

---

## ⚠️ The Golden Rule: When Does Sliding Window FAIL?

Before applying Sliding Window, check **Monotonicity**:

> *If expanding `right` breaks the condition, does shrinking `left` reliably move us back toward satisfying it?*

- **✅ Works:** Positive integers (adding elements increases sum, removing decreases sum), frequency counts, distinct elements.
- **❌ FAILS (Use Prefix Sum + HashMap instead):** **Negative numbers** in subarray sum problems (e.g., LC 560: *Subarray Sum Equals K* with negative numbers). With negatives, expanding `right` can *decrease* the sum and shrinking `left` can *increase* it—so pointers lose their direction.

---

## 📋 Summary Mental Checklist for Any Subarray/Substring Problem

1. **🔎 Does it say "subarray" or "substring" (contiguous)?**
   - If no $\rightarrow$ not sliding window.

2. **🔎 Are there negative numbers (in a sum problem)?**
   - If yes $\rightarrow$ **Prefix Sum + HashMap**.

3. **🔎 What is it asking for?**
   - **Fixed size $K$** $\rightarrow$ Slide both `left` and `right` together once size hits $K$.
   - **Longest (`<= K`)** $\rightarrow$ Shrink `while` (or `if`) invalid; update `maxLen` outside.
   - **Shortest (`>= K`)** $\rightarrow$ Shrink `while` valid; update `minLen` *inside* the `while` loop.
   - **Count (`== K`)** $\rightarrow$ `atMost(K) - atMost(K - 1)`, adding `right - left + 1` at each step.
