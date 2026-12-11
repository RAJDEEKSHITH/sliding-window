#include <bits/stdc++.h>

using namespace std;

// Approach 1: Brute Force
// Time Complexity: O(n^2) - Evaluates substrings starting at i and breaks early once changes > k.
// Space Complexity: O(26) -> O(1) - Fixed frequency array for uppercase English letters.
int characterReplacementBrute(const string& s, int k) {
    int n = s.size();
    int maxLen = 0;
    for (int i = 0; i < n; ++i) {
        vector<int> hash(26, 0);
        int maxFreq = 0;
        for (int j = i; j < n; ++j) {
            ++hash[s[j] - 'A'];
            maxFreq = max(hash[s[j] - 'A'], maxFreq);
            int changes = (j - i + 1) - maxFreq;
            if (changes <= k) {
                maxLen = max(j - i + 1, maxLen);
            } else {
                break;
            }
        }
    }
    return maxLen;
}

// Approach 2: Better (Sliding Window with maxFreq Recalculation)
// Time Complexity: O(2n * 26) -> O(n) - Each pointer moves at most n times; rescanning 26 chars is O(1).
// Space Complexity: O(26) -> O(1) - Fixed frequency array of 26 integers.
int characterReplacementBetter(const string& s, int k) {
    int n = s.size();
    int maxLen = 0;
    int left = 0, right = 0, maxFreq = 0;
    vector<int> hash(26, 0);

    while (right < n) {
        ++hash[s[right] - 'A'];
        maxFreq = max(hash[s[right] - 'A'], maxFreq);

        while ((right - left + 1) - maxFreq > k) {
            --hash[s[left] - 'A'];
            ++left;
            maxFreq = 0;
            for (int freq : hash) {
                maxFreq = max(freq, maxFreq);
            }
        }

        if ((right - left + 1) - maxFreq <= k) {
            maxLen = max(right - left + 1, maxLen);
        }
        ++right;
    }
    return maxLen;
}

// Approach 3: Optimal (Non-Shrinking Sliding Window without maxFreq Recalculation)
// Time Complexity: O(n) - Single pass with strictly O(1) work per step (no 26-char rescan or inner loop).
// Space Complexity: O(26) -> O(1) - Fixed frequency array of 26 integers.
int characterReplacementOptimal(const string& s, int k) {
    int n = s.size();
    int maxLen = 0;
    int left = 0, right = 0, maxFreq = 0;
    vector<int> hash(26, 0);

    while (right < n) {
        ++hash[s[right] - 'A'];
        maxFreq = max(hash[s[right] - 'A'], maxFreq);

        // If invalid, shift window forward by 1 without shrinking below best length
        if ((right - left + 1) - maxFreq > k) {
            --hash[s[left] - 'A'];
            ++left;
        }

        if ((right - left + 1) - maxFreq <= k) {
            maxLen = max(right - left + 1, maxLen);
        }
        ++right;
    }
    return maxLen;
}

int main() {
    string s = "AABABBA";
    int k = 1;
    cout << "Brute: " << characterReplacementBrute(s, k) << '\n';
    cout << "Better: " << characterReplacementBetter(s, k) << '\n';
    cout << "Optimal: " << characterReplacementOptimal(s, k) << '\n';
    return 0;
}