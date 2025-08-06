#include <vector>
#include <algorithm>
using namespace std;

bool canPlaceCows(const vector<int> &positions, int cows, int minDist) {
    int placed = 1;  // Placed first cow at the first stall
    int lastPosition = positions[0];

    for (int i = 1; i < positions.size(); ++i) {
        if (positions[i] - lastPosition >= minDist) {
            placed++;
            lastPosition = positions[i];
        }

        if (placed >= cows) return true;  // Successfully placed all cows
    }
    return false;  // Not possible to place all cows
}

int maxMinDistance(vector<int> &stalls, int cows) {
    sort(stalls.begin(), stalls.end());

    int low = 1;  // Minimum possible distance
    int high = stalls.back() - stalls.front();  // Maximum possible distance
    int best = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (canPlaceCows(stalls, cows, mid)) {
            best = mid;         // Try for a larger distance
            low = mid + 1;
        } else {
            high = mid - 1;     // Try for a smaller distance
        }
    }

    return best;
}
