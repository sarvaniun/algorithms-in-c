#include <stdio.h>

void swap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int A[], int low, int high){
    int pivot_pos = low;
    int pivot_val = A[pivot_pos];
    
    int i = pivot_pos;
    int j = high+1;
    do{
        do{
            i++;
        } while(i <= high && A[i] < pivot_val); //when u write repeat-until, u write A[i] >= pivot u stop
        do{
            j--;
        } while(j >= low && A[j] > pivot_val);
        swap(&A[i], &A[j]);
    } while(i < j);
    //crossover happened or i and j are overlapping at the pivot
    //last swap that we did is wrong, so unswap

    swap(&A[i], &A[j]);
    swap(&A[j], &A[pivot_pos]);
    return j;
}

void quick_sort(int A[], int low, int high){
    if(low < high){
        int s = partition(A, low, high);    
        quick_sort(A, low, s-1);
        quick_sort(A, s+1, high);
    }
}

void print_array(int A[], int n){
    for(int i = 0; i<n; i++){
        printf("%d ", A[i]);
    }
    printf("\n");
}

int main(){
    int A[] = {5,3,1,9,8,7,4,2};
    int n = 8;

    quick_sort(A, 0, n-1);
    print_array(A, n);
    return 0;
}