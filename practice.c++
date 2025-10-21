#include<bits/stdc++.h> 
using namespace std;

int kadane(vector<int>& nums) {
    int max_sum = nums[0];
    int current_sum = nums[0];
    for (int i = 1; i < nums.size(); ++i) {
        current_sum = max(nums[i], current_sum + nums[i]);
        max_sum = max(max_sum, current_sum);
    }
    return max_sum;
}

int maxSubarraySumCircular(vector<int>& nums) {
    int total_sum = 0;
    for (int num : nums)
        total_sum += num;
 int max_subarray_sum = kadane(nums);
    for (int& num : nums)
        num = -num;
    int min_subarray_sum = kadane(nums);
    if (min_subarray_sum + total_sum == 0)
        return max_subarray_sum;
    int max_circular_subarray_sum = total_sum + min_subarray_sum;
    return max(max_subarray_sum, max_circular_subarray_sum);
}

int main() {
    int n;
    cin>>n;
    vector<int> nums(n);
    for(int i=0;i<n;i++){
        cin>>nums[i];
    }
    cout <<maxSubarraySumCircular(nums) << endl ;
    return 0;
}