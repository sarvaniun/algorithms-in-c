//transform and conquer approach
#include <stdio.h>
#include "sort_utils.h"

int search_key(int A[], int n, int key){
    quicksort(A, 0, n-1);
    int low = 0;
    int high = n-1;
    while(low <= high){
        int mid = (low+high)/2;
        if(A[mid] == key) return mid;
        else if (A[mid] < key){
            low = mid+1;
        }
        else if (A[mid] > key){
            high = mid-1;
        }
    }
    return -1;
}

int main(){
    int A[] = {9,8,6,2,3,4,0,5,7};
    int key = 1;
    if(search_key(A, 9, key) != -1){
        printf("%d is present in the array.\n", key);
    }
    printf("%d is not present in the array,\n", key);
    return 0;
}