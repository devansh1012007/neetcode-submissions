/*
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int m = static_cast<int>(matrix.size());
        int n = static_cast<int>(matrix[0].size());
        int r = m*n-1;
        int l= 0;
        while (r>=l){
            int mid = l + (r - l) / 2;
            int mid1= mid/n;
            int mid2= mid%n;
            if (matrix[mid1][mid2] == target) {return true;} 
            else if (matrix[mid1][mid2] > target) {r = mid - 1;} 
            else {l = mid + 1;}
        }
        return false;
    }
};
*/
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        if (matrix.empty() || matrix[0].empty()) {
            return false;
        }

        const int m = static_cast<int>(matrix.size());
        const int n = static_cast<int>(matrix[0].size());

        // Fast out-of-range check
        if (target < matrix[0][0] || target > matrix[m - 1][n - 1]) {
            return false;
        }

        // Step 1: Find candidate row via last element of each row
        int top = 0;
        int bottom = m - 1;
        while (top <= bottom) {
            int midRow = top + ((bottom - top) >> 1);
            if (matrix[midRow][n - 1] == target) {
                return true;
            }
            if (matrix[midRow][n - 1] < target) {
                top = midRow + 1;
            } else {
                bottom = midRow - 1;
            }
        }

        if (top >= m) {
            return false;
        }

        // Step 2: Binary search inside the selected row (no / or % needed)
        const auto& row = matrix[top];
        int left = 0;
        int right = n - 1;
        while (left <= right) {
            int midCol = left + ((right - left) >> 1);
            int val = row[midCol];
            if (val == target) {
                return true;
            }
            if (val < target) {
                left = midCol + 1;
            } else {
                right = midCol - 1;
            }
        }

        return false;
    }
};