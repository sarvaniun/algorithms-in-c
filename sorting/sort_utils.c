#include <stdio.h>

void swap(int* a, int* b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int A[], int low, int high){
    int i = low;
    int pivot = A[low];
    int j = high+1;

    do{
        do{
            i++;
        } while (A[i] <= pivot && i <= high);
        do{
            j--;
        } while (A[j] > pivot && j >= low);
        swap(&A[i], &A[j]);
    } while (i < j);

    swap(&A[i], &A[j]);
    swap(&A[j], &A[low]);
    return j;
}

void quicksort(int A[], int low, int high){
    if(low < high){
        int s = partition(A, low, high);
        quicksort(A, low, s-1);
        quicksort(A, s+1, high);
    }
}