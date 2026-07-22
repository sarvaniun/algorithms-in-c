#include <stdio.h>

void insertion_sort_bottom_up(int A[], int n){
    //sorts the given list of elements using insertion sort, ADT : Decrease and Conquer (Decrease by a constant factor)
    //I/P: array of elements, size of the array
    //O/P: sorted array in ascending order (doesn't return since array is anyway pass by reference always)

    for(int i = 1; i<n; i++){
        //i is the index of the key element
        int key = A[i];
        int j = i-1; //the last element of the sorted region

        while(j>=0 && A[j]>key){
            A[j+1] = A[j];
            j--;
        }
        A[j+1] = key;
    }
}

void test(int A[], int n){
    insertion_sort_bottom_up(A, n);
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