#include <bits/stdc++.h>

using namespace std;

// Time Complexity: O(2n) -> O(n) - Both l and r move forward at most n times
//                                  across the entire run.
// Space Complexity: O(k) - The map holds at most k + 1 keys at any point.
int lengthOfLongestSubstringKDistinct(const string& s, int k) {
    if (k == 0 || s.empty()) return 0;

    int n = s.size();
    int l = 0, r = 0;
    int maxLen = 0;
    unordered_map<char, int> mp;

    while (r < n) {
        mp[s[r]]++;

        // Shrink window until distinct characters <= k
        while (mp.size() > k) {
            mp[s[l]]--;
            if (mp[s[l]] == 0) {
                mp.erase(s[l]);
            }
            l++;
        }

        maxLen = max(maxLen, r - l + 1);
        r++;
    }

    return maxLen;
}

int main() {
    cout << lengthOfLongestSubstringKDistinct("eceba", 2) << '\n'; // Output: 3 ("ece")
    cout << lengthOfLongestSubstringKDistinct("aa", 1) << '\n';    // Output: 2 ("aa")
    return 0;
}