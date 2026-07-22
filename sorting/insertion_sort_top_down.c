#include <stdio.h>

void insertion_sort_top_down(int A[], int n){
    if(n==1){
        return;
    }
    insertion_sort_top_down(A, n-1);
    int key = A[n-1];
    int j = n-2;
    while(j>=0 && A[j]>key){
        A[j+1] = A[j];
        j--;
    }
    A[j+1] = key;
}

void test(int A[], int n){
    insertion_sort_top_down(A, n);
    printf("Sorted Array: \n");
    for(int i = 0; i<6; i++){
        printf("%d ", A[i]);
    }
    printf("\n");
}

int main(){
    int A[] = {11, 12, 14, 1, 2, 5};
    test(A, 6);
    return 0;
}