class Solution {
public:
    int maxArea(std::vector<int>& heights) {
        if (heights.size() < 2) return 0;

        auto l = heights.begin();
        auto r = heights.end() - 1;
        int maxa= 0;

        while (l < r) {
            int width = static_cast<int>(r - l);
            int height = (*l >= *r) ? *r-- : *l++;
            maxa = std::max(maxa, width * height);
        }

        return maxa;
    }
};
/*simple approch : start from both ends; cal and upaded; move the shorter side
lets test if not taking int ittrator will be faster, idts it will
results :- after effect : beats 99% and 108.7mb*/ 