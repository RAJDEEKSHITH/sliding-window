#include <bits/stdc++.h>

using namespace std;

// TC: O(N^2)
// SC: O(3) -> O(1)
int totalFruitBrute(vector<int>& fruits) {
      int n = fruits.size();
      int maxLen = 0;
      for(int i = 0; i < n; ++i) {
        unordered_set<int> st;
        for(int j = i; j < n; ++j) {
            st.insert(fruits[j]);
            if(st.size() > 2) break;
            int len = j - i + 1;
            maxLen = max(len, maxLen);
        }
      }
      return maxLen;
}

// TC: O(N) + O(N)
// SC: O(3) -> O(1)
int totalFruitBetter(vector<int>& fruits) {
      int n = fruits.size();
      int maxLen = 0;
      unordered_map<int,int> mp;
      int left = 0, right = 0;
      while(right < n) {
        ++mp[fruits[right]];
        while(mp.size() > 2) {
            --mp[fruits[left]];
            if(mp[fruits[left]] == 0) mp.erase(fruits[left]);
            ++left;
        }
        if(mp.size() <= 2) {
            int len = right - left + 1;
            maxLen = max(len, maxLen);
        }
        ++right;
      }
      return maxLen;
}


// TC: O(N)
// SC: O(N) -> O(1)
int totalFruitOpt(vector<int>& fruits) {
      int n = fruits.size();
      int maxLen = 0;
      unordered_map<int,int> mp;
      int left = 0, right = 0;
      while(right < n) {
        ++mp[fruits[right]];
        if(mp.size() > 2) {
            --mp[fruits[left]];
            if(mp[fruits[left]] == 0) mp.erase(fruits[left]);
            ++left;
        }
        if(mp.size() <= 2) {
            int len = right - left + 1;
            maxLen = max(len, maxLen);
        }
        ++right;
      }
      return maxLen;
}

int main() {
    
    return 0;
}