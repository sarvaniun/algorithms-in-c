#include <stdio.h>

int removeElement(int* nums, int numsSize, int val) {
    int candidate = numsSize-1;
    int i = 0;

    while(i < numsSize && i < candidate && candidate >= 0){
        if(nums[i] == val){
            while(nums[candidate] == val && candidate > i){
                candidate--;
            }
            if(candidate <= i){
                break; //stop, we're done!
            } 
            //swap candidate and i (candidate >= i)
            int temp = nums[i];
            nums[i] = nums[candidate];
            nums[candidate] = temp;
            candidate--;
        }
        i++;
    }
    if(candidate >=0 && nums[candidate] == nums[i] && nums[i] == val){
        return candidate;
    }
    return (candidate+1);
}

int main(){
    int nums[] = {1};
    int val = 1;
    int numsSize = 1;

    int k = removeElement(nums, numsSize, val);
    printf("%d\n", k);
    for(int i = 0; i < k; i++){
        printf("%d ", nums[i]);
    }
    printf("\n");
}