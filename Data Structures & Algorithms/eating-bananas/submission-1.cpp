#include <algorithm>
#include <numeric>
#include <vector>

class Solution {
public:
    int minEatingSpeed(std::vector<int>& piles, int h) {
        const long long n = static_cast<long long>(piles.size());
        if (h < n) return -1; // impossible: at least 1 hour per pile

        long long sum = 0;
        int maxPile = 1;
        for (int p : piles) {
            sum += p;
            if (p > maxPile) maxPile = p;
        }

        int l = static_cast<int>(std::max<long long>(1, (sum + h - 1) / h));
        int r = maxPile;
        int res = r;

        while (l <= r) {
            int k = l + (r - l) / 2;

            long long totalTime = 0;
            for (int p : piles) {
                totalTime += 1 + (p - 1) / k; // exact integer ceiling, no overflow past p
                if (totalTime > h) break;     // prune early
            }

            if (totalTime <= h) {
                res = k;
                r = k - 1;
            } else {
                l = k + 1;
            }
        }
        return res;
    }
};
// approch : sort --> apply binary search with a checking condition which which takes in count hours,etc and compare it with curr min. 
// we need to update the min, initail min is the biggest pile --> this reduction of min required BS also, there is no fancy method to check it, u just sum via iterating the arr. 
// i have a feeling we can optimize that with avg calculated and then changing accogingly but that relayes on assumtion that the seep is always related to any given element of arr. 