#include <bits/stdc++.h>
using namespace std;

// This function checks whether we can complete all chapters in 'n' days
// if we assume that the maximum time allowed per day is 'mid'.
bool canCompleteInDays(int n, int m, vector<int>& time, long long mid) {
    int dayCount = 1;
    long long currentTime = 0;

    for (int i = 0; i < m; i++) {
        if (time[i] > mid) return false; // Cannot assign this chapter to any day

        if (currentTime + time[i] <= mid) {
            currentTime += time[i];  // Add this chapter to current day's time
        } else {
            dayCount++;             // Move to next day
            currentTime = time[i];  // Start new day with this chapter

            if (dayCount > n) return false; // More days needed than available
        }
    }

    return true;
}

// Main function to find the minimum time Ayush should study in a day
long long ayushGivesNinjatest(int n, int m, vector<int> time) {
    long long low = 0, high = 0;

    for (int t : time) high += t;  // Upper bound is sum of all chapters

    long long answer = -1;

    while (low <= high) {
        long long mid = low + (high - low) / 2;

        if (canCompleteInDays(n, m, time, mid)) {
            answer = mid;         // Possible solution, try to minimize it
            high = mid - 1;
        } else {
            low = mid + 1;        // Not possible, try higher limit
        }
    }

    return answer;
}
