#include <bits/stdc++.h>

using namespace std;

// Approach 1: Brute Force
// Time Complexity: O(n^2) - Outer loop runs n times; inner loop runs up to n times
//                           (or up to 256 for ASCII).
// Space Complexity: O(1) - Fixed-size vector of 256 integers allocated per iteration.
int longestSubString(const string& s) {
    int n = s.size();
    int maxLen = 0; // Initialized to 0 so an empty string "" returns 0 instead of INT_MIN
    for (int i = 0; i < n; i++) {
        vector<int> seen(256, -1);
        for (int j = i; j < n; j++) {
            unsigned char c = s[j];
            if (seen[c] == 1) break;
            int len = j - i + 1;
            maxLen = max(len, maxLen);
            seen[c] = 1;
        }
    }
    return maxLen;
}

// Approach 2: Optimal Sliding Window
// Time Complexity: O(n) - Right pointer r traverses the string once; left pointer l only
//                         moves forward.
// Space Complexity: O(1) - Fixed-size lookup table of 256 integers regardless of input
//                          string length.
int longestSubStringOpt(const string& s) {
    int n = s.size();
    int maxLen = 0;
    int l = 0, r = 0;
    vector<int> seen(256, -1); // Stores the last seen index of each character

    while (r < n) {
        unsigned char c = s[r];
        // Check if character c was already seen INSIDE the current window [l, r]
        if (seen[c] >= l) {
            l = seen[c] + 1; // Jump left pointer past the previous occurrence
        }
        seen[c] = r; // Update last seen index of c
        maxLen = max(maxLen, r - l + 1);
        r++;
    }
    return maxLen;
}

int main() {
    string s1 = "abcabcdeabcdef";
    cout << longestSubString(s1) << '\n';
    cout << longestSubStringOpt(s1) << '\n';
    return 0;
}

/*

NOTES:-
1. Why `unsigned char c = s[r]` and size `256`?
   - In C++, `char` is typically signed (-128 to 127). Any extended ASCII character
      with value >= 128 wraps into a negative number (e.g., 233 becomes -23).
   - Indexing `seen[s[r]]` with a negative value causes out-of-bounds undefined behavior
     (heap-buffer-overflow / crash). Casting to `unsigned char` maps all 8-bit values
    safely to [0, 255], which requires a vector of size 256.
  
2. Using `>` would miss the `seen[c] == l` case and allow duplicate characters.

 */