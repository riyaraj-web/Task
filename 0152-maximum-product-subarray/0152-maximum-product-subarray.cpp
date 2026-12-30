class Solution {
public:
    int maxProduct(vector<int>& nums){
        int n = nums.size();
        long long best = nums[0];
        for (int i = 0; i < n; i++){
            long long prod = 1;
            for (int j = i; j < n; j++){
                prod *= nums[j];
                best = max(best, prod);
                if (prod > INT_MAX || prod < INT_MIN) break;
            }
        }
        return best;
    }
};