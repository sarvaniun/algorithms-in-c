#include <stdio.h>

//find the kth smallest element

void swap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

int lomuto_partition(int A[], int l, int r){
    int s = l;
    int i = l+1;

    int pivot = A[l];

    while(i != r){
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

int quick_select(int A[], int l, int r, int k){
    int s = lomuto_partition(A, l, r);
    if(s == l+k-1) return A[s];
    else if(s < l+k-1){ //if s<l+k-1 then the split pos is less than required pos, so search right side
        quick_select(A, s+1, r, k-s-1);
    }
    else if(s > l+k-1){ //if s>l+k-1 then the split pos is greater than required pos, so search left side
        quick_select(A, l, s-1, k);
    }
}

int main(){
    int A[] = {4,1,10,8,7,12,9,2,15};
    int n = 9;
    printf("The 5th smallest element is %d\n", quick_select(A, 0, n-1, 5));
    return 0;
}