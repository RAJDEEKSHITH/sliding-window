#include <bits/stdc++.h>

using namespace std;

// Approach 1: Brute Force
// Time Complexity: O(n^2) - Checks every possible substring starting at i and ending at j.
// Space Complexity: O(1) - Uses a fixed-size vector of 3 integers.
int numberOfSubstringsBrute(const string& s) {
    int n = s.size();
    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        vector<int> hash(3, 0);
        for (int j = i; j < n; ++j) {
            hash[s[j] - 'a'] = 1;
            int distinct = hash[0] + hash[1] + hash[2];
            if (distinct == 3) {
                // Once all 3 characters are present at j, every extension from j to n-1 is also valid
                cnt += (n - j);
                break;
            }
        }
    }
    return cnt;
}

// Approach 2: Standard Sliding Window (Two Pointers)
// Time Complexity: O(2n) -> O(n) - Both l and r move forward at most n times.
// Space Complexity: O(1) - Uses a fixed-size frequency vector of 3 integers.
int numberOfSubstringsSlidingWindow(const string& s) {
    int n = s.size();
    int cnt = 0;
    int l = 0, r = 0;
    vector<int> freq(3, 0);

    while (r < n) {
        freq[s[r] - 'a']++;

        // Shrink from left while the window still contains all 3 characters
        while (freq[0] > 0 && freq[1] > 0 && freq[2] > 0) {
            // Every substring starting at l and ending at r, r+1, ..., n-1 is valid
            cnt += (n - r);
            freq[s[l] - 'a']--;
            l++;
        }
        r++;
    }
    return cnt;
}

// Approach 3: Optimal (Last Seen Index)
// sliding window approach
// with every character there is a sustring that ends
// for every character we need to figure out the minimum window
// ex : bbacba
// if l = 2 and r = 5, no of substring is l + 1 which have contains all 3 chars
// Time Complexity: O(n) - Single pass through the string with O(1) work per character.
// Space Complexity: O(1) - Uses a fixed-size vector of 3 integers.
int numberOfSubstringsOptimal(const string& s) {
    int n = s.size();
    int cnt = 0;
    vector<int> lastSeen(3, -1);
    for (int i = 0; i < n; i++) {
        lastSeen[s[i] - 'a'] = i;
        if (lastSeen[0] != -1 && lastSeen[1] != -1 && lastSeen[2] != -1) {
            cnt += 1 + min({lastSeen[0], lastSeen[1], lastSeen[2]});
        }
    }
    return cnt;
}

int main() {
    string s = "abcabc";
    cout << "Brute Force: " << numberOfSubstringsBrute(s) << '\n';
    cout << "Sliding Window: " << numberOfSubstringsSlidingWindow(s) << '\n';
    cout << "Optimal: " << numberOfSubstringsOptimal(s) << '\n';
    return 0;
}