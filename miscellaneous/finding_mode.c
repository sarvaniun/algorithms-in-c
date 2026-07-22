//using transform and conquer
#include <stdio.h>
#include "sort_utils.h"

int find_mode(int A[], int n){
    quicksort(A, 0, n-1);
    int i = 0;
    int mv = 0;
    int mf = 0;
    while(i < n){
        int rv = A[i];
        int rl = 1;
        while(i+rl <= n-1 && A[i+rl] == A[i]){
            rl++;
        }
        if(rl > mf){
            mf = rl;
            mv = rv;
        }
        i = i+rl;
    }
    return mv;
}

int main(){
    int A[] = {9,9,8,6,6,2,3,4,0,9};
    printf("%d\n", find_mode(A, 10));
    return 0;
}