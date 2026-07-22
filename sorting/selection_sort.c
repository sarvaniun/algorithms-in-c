#include <stdio.h>

void swap(int *a, int* b){
    int temp = *a;
    *a = *b;
    *b = temp;
    return;
}

void selection_sort(int arr[], int n){
    //u have to pass both the array and the size of the array, ok?
    //remember gamini maam told that time in class, vandana maam also told it now, so dont forget it
    for(int i = 0; i < n-1; i++){
        //i goes from 0 to n-2
        int minpos = i;
        for(int j = i+1; j < n; j++){
            if(arr[j] < arr[i]){
                minpos = j;
            }
        }
        if(minpos != i){
            swap(&arr[i], &arr[minpos]);
        }
    }
}

void test(int arr[], int n){
    selection_sort(arr, n);
    printf("Sorted array : ");
    for(int i = 0; i < n; i++){
        printf("%d ", arr[i]);
    }
    printf("\n");
    printf("_________________________\n");
}

int main(){
    int arr[5] = {9,2,5,4,1};
    test(arr, 5);
    return 0;
}