/* approch :
- Keep track of lowest and highest values
- Make sure the 2 values in cronological order
- update highest vla

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        if (prices.empty()) return 0;
        
        int op = 0;
        int low = 0; 
        int high = 0;
        size_t pt = 0;

        while (pt < prices.size()) {
            if (prices[pt] > prices[high]) {
                high = pt;
            } else if (prices[pt] < prices[low]) {
                low = high = pt;
            }
            
            int temp = prices[high] - prices[low];
            if (temp > op) {
                op = temp;
            }
            pt++;
        }
        return op;
    }
};
*/

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int min_price = INT_MAX;
        int max_profit = 0; 
        for (int price : prices) {
            if (price < min_price) {
                min_price = price;
            } else {
                max_profit = max(max_profit, price - min_price);
            }
        }
        return max_profit;
    }
};