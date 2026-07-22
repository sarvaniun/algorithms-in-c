#include <stdio.h>

void swap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

int lomuto_partition(int A[], int l, int r){
    int s = l;
    int i = l+1;

    int pivot = A[l];

    while(i <= r){
        if(A[i] > pivot){
            i++;
        }
        else if(A[i] <= pivot){
            s = s+1;
            swap(&A[s], &A[i]);
            i++;
        }
    }

    swap(&A[s], &A[l]);
    return s;
}

void print_array(int A[], int l, int r){
    for(int i = l; i<=r; i++){
        printf("%d ", A[i]);
    }
    printf("\n");
}

void quick_sort(int A[], int l, int r){
    if(l < r){
        int s = lomuto_partition(A, l, r);
        quick_sort(A, l, s-1);
        quick_sort(A, s+1, r);
    }
}

int main(){
    int A[] = {4,1,10,8,7,12,9,2,15};
    int n = 9;
    quick_sort(A, 0, n-1);
    print_array(A, 0, n-1);
    return 0;
}