/** approch :
// 1) we can do it in O(n) complexity , the approch is going to be simler to water container problem:
// if keep track of high , untill we find higher or equal point (and we cal the water between them) and as we move forward all the low points are also added to the stack for calculation or just keep track of there sum 
// 2) for 2 pointer approch, imp maths formula : (I needed help with formula, i had rough idea )

If leftMax < rightMax:
Move l right.
Update leftMax.
Add leftMax - height[l] to the result.
Else:
Move r left.
Update rightMax.
Add rightMax - height[r] to the result.
**/
class Solution {
public:
    int trap(vector<int>& height) {
        int l = 0;
        int lmax = height[l];
        int r = height.size()-1;
        int rmax = height[r];
        int ans = 0;
        while (l<r){
            if (lmax > rmax){
                r--;
                rmax = max(rmax,height[r]) ;
                ans += rmax - height[r];
            }
            else{
                l++;
                lmax = max(lmax,height[l]);
                ans += lmax-height[l];
            }
        }
        return ans;
    }
};
