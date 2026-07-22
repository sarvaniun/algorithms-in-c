#include <stdio.h>

void bubble_sort(int A[], int n){
    for(int i = 0; i < n-1; i++){ //i is just to keep till where to go. 
        //region to examine is the j region
        //if that is sorted then no. of swaps = 0, then stop
        //the right side of this region is the already sorted region, we dont need to care abt that since we alr sorted it 
        int swaps = 0;
        for(int j = 0; j < n-i-1; j++){
            if(A[j] > A[j+1]){
                //out of order, so swap
                swap(&A[j], &A[j+1]);
                swaps++;
            }
        }
        if(swaps == 0){
            break;
            //list is sorted, so break from the loop, no need to continue further since it is alr sorted
        }
    }
}
//in the best case - already sorted list -> you need to compare each pair once so you make n-1 comparisons (n-2-0+1 = n-1 comps)
//and that's it! so the best case is theta(n-1) ~ theta(n). 
//in crude version of bubble sort still it will be theta(n^2).
//selection sort it is always theta(n^2), there's no best/worst/avg case in selection sort since no. of comps dont depend on the pattern at all
//irrespective of pattern in selection sort you still need to perform all the comparisons to verify that the list is sorted even in the best case of the array being sorted alr.
//in crude version of bubble sort also it is always theta(n^2) since there also you examine the entire array and all the pairs if they are in order, you dont stop in between
//this disadvantage of bubble sort is optimized here so that if the no. of swaps = 0 then u can stop, reducing the best time complexity to theta(n) from theta(n^2) in crude bubble sort and selection sort.

int main(){
    return 0;
}