#include <stdio.h>
#include <stdlib.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    int* arr = (int*)malloc(*returnSize);
    for(int i = 0; i < numsSize - 1; i++){
        int sum = 0;
        for(int j = i+1; j < numsSize; j++){
            sum = nums[i] + nums[j];
            if(sum == target){
                arr[0] = nums[i];
                arr[1] = nums[j];
                return arr;
            }
        }
    }
    return NULL;
}

int main(){
    int arr[2];
    int nums[] = {2, 7, 11, 15};
    int numsSize = 4;
    int target = 9;
    int returnSize = sizeof(arr);
    twoSum(nums, numsSize, target, &returnSize);
}