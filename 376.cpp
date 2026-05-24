#include <vector>
#include <algorithm>
using namespace std;
class Solution {
public:
    int wiggleMaxLength(vector<int>& nums) {
        int n = nums.size();
        if (n < 2) return n;

        int prediff = 0;
        int count = 1;   

        for (int i = 1; i < n; i++) {
            int curdiff = nums[i] - nums[i - 1]; 
            if ((curdiff > 0 && prediff <= 0) || (curdiff < 0 && prediff >= 0)) {
                count++;
                prediff = curdiff;
            }
        }
        return count;
    }
};