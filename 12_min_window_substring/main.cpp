#include <bits/stdc++.h>
#define enl '\n'
#define sz(s) (int)s.size()
using namespace std;

// Helper: checks if every character in t appears at least as many times in sHash
bool containsAll(const vector<int>& sHash, const vector<int>& tHash) {
    for (int i = 0; i < 256; ++i) {
        if (sHash[i] < tHash[i]) return false;
    }
    return true;
}

// Brute Force Solution
// TC: O(N^2 * 256) = O(N^2) — outer loop runs N times, inner loop up to N times, containsAll checks 256 ASCII slots
// SC: O(256) = O(1) auxiliary space
string minWindowBrute(string s, string t) {
    int n = s.size();
    vector<int> tHash(256, 0);
    for (char ch : t) ++tHash[ch];

    int minLen = INT_MAX;
    int startIdx = -1;

    for (int i = 0; i < n; ++i) {
        vector<int> sHash(256, 0);
        for (int j = i; j < n; ++j) {
            ++sHash[s[j]];
            if (containsAll(sHash, tHash)) {
                if (j - i + 1 < minLen) {
                    minLen = j - i + 1;
                    startIdx = i;
                }
                break; // No need to expand j further; it will only make the window longer
            }
        }
    }

    return (startIdx == -1) ? "" : s.substr(startIdx, minLen);
}

// Optimal Solution (Sliding Window)
// TC: O(|S| + |T|) — 'right' moves |S| times, 'left' moves at most |S| times, plus |T| to build the map
// SC: O(256) = O(1) auxiliary space
string minWindowOptimal(string s, string t) {
    if (s.empty() || t.empty() || s.size() < t.size()) return "";

    vector<int> hash(256, 0);
    for (char ch : t) ++hash[ch];

    int left = 0, right = 0;
    int required = t.size(); // Total characters from t we still need to match
    int minLen = INT_MAX;
    int startIdx = -1;

    while (right < s.size()) {
        // If s[right] is still needed for t, decrement required count
        if (hash[s[right]] > 0) {
            --required;
        }
        // Decrement frequency (characters not in t will go negative)
        --hash[s[right]];

        // Once all characters of t are inside [left, right], shrink from left to minimize length
        while (required == 0) {
            if (right - left + 1 < minLen) {
                minLen = right - left + 1;
                startIdx = left;
            }

            // Put s[left] back into the needed pool
            ++hash[s[left]];
            // If its count becomes > 0, we just dropped a required character of t
            if (hash[s[left]] > 0) {
                ++required;
            }
            ++left;
        }

        ++right;
    }

    return (startIdx == -1) ? "" : s.substr(startIdx, minLen);
}

int main() {
    string s = "ADOBECODEBANC";
    string t = "ABC";
    cout << "Brute:   " << minWindowBrute(s, t) << enl;
    cout << "Optimal: " << minWindowOptimal(s, t) << enl;
    cout<<sz(s)<<enl;
    return 0;
}