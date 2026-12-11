#include <bits/stdc++.h>

using namespace std;

// Time Complexity: O(k) - We iterate through the first k elements once, and then slide the window k times.
// Space Complexity: O(1) - Only a fixed number of integer variables are used regardless of input size.
int maxScore(vector<int> &cardPoints, int k) {
    int n = cardPoints.size();
    int sum = 0;
    for (int i = 0; i < k; i++) {
        sum += cardPoints[i];
    }
    int maxSum = sum;
    int l = k - 1, r = n - 1;
    while (l >= 0) {
        sum -= cardPoints[l--];
        sum += cardPoints[r--];
        maxSum = max(sum, maxSum);
    }
    return maxSum;
}

int main() {
    
    return 0;
}