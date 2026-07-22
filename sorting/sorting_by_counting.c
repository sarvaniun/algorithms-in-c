#include <stdio.h>

void sort_by_counting(int A[], int B[], int n){
    //ADT used : Input enhancement
    //Sorts the given list of elements in ascending order using sorting by counting method
    //Input: A list of elements A[0..n]
    //Output: A sorted list of elements of A in B[0..n]
    int count[n];
    //initialise the count array
    for(int i = 0; i<n; i++){
        count[i] = 0; 
    }
    //find the counts of no of elements less than a particular element and write in count
    for(int i = 0; i<=n-2; i++){
        for(int j = i+1; j <= n-1; j++){
            if(A[i] < A[j]){
                //assuming duplicates dont exist here
                count[j]++;
            } else {
                count[i]++;
            }
        }
    }
    //place them in the output array B in the appropriate position
    for(int i = 0; i < n; i++){
        B[count[i]] = A[i];
    }
}

int main(){
    int arr[] = {9, 5, 7, 6, 4, 8};
    int n = 6;
    int arr1[n];
    sort_by_counting(arr, arr1, n);
    for(int i = 0; i<n; i++){
        printf("%d ", arr1[i]);
    }
    printf("\n");
    return 0;
}