
class Solution {
public:

    // Function to count reverse pairs and merge two sorted halves
    int merge(vector<int>& nums, int low, int mid, int high) {

        int count = 0;
        int j = mid + 1;

        // Step 1: Count reverse pairs
        for(int i = low; i <= mid; i++) {

            while(j <= high && (long long)nums[i] > 2LL * nums[j]) {
                j++;
            }

            count += (j - (mid + 1));
        }

        // Step 2: Merge two sorted halves
        vector<int> temp;

        int left = low;
        int right = mid + 1;

        while(left <= mid && right <= high) {

            if(nums[left] <= nums[right]) {
                temp.push_back(nums[left]);
                left++;
            }
            else {
                temp.push_back(nums[right]);
                right++;
            }
        }

        // Add remaining elements from left half
        while(left <= mid) {
            temp.push_back(nums[left]);
            left++;
        }

        // Add remaining elements from right half
        while(right <= high) {
            temp.push_back(nums[right]);
            right++;
        }

        // Step 3: Copy sorted elements back
        for(int i = low; i <= high; i++) {
            nums[i] = temp[i - low];
        }

        return count;
    }

    // Function to divide the array using Merge Sort
    int mergeSort(vector<int>& nums, int low, int high) {

        int count = 0;

        // Base condition
        if(low >= high) {
            return count;
        }

        int mid = low + (high - low) / 2;

        // Divide left half
        count += mergeSort(nums, low, mid);

        // Divide right half
        count += mergeSort(nums, mid + 1, high);

        // Count reverse pairs and merge
        count += merge(nums, low, mid, high);

        return count;
    }

    // Main LeetCode function
    int reversePairs(vector<int>& nums) {

        if(nums.empty()) {
            return 0;
        }

        return mergeSort(nums, 0, nums.size() - 1);
    }
};
