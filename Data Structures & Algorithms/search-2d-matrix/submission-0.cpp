class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int m = matrix.size();
        int n = matrix[0].size();
        int r = m*n-1;
        int l= 0;
        while (r>=l){
            int mid = l + (r - l) / 2;
            int mid1= mid/n;
            int mid2= mid%n;
            if (matrix[mid1][mid2] == target) {
                return true;
            } else if (matrix[mid1][mid2] > target) {
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return false;
    }
};
