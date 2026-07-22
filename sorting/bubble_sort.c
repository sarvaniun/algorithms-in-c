#include <stdio.h>

void swap(int* a, int* b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int arr[], int n){
    for(int i = 0; i < n-1; i++){
        for(int j = 0; j < n-1-i; j++){
            if(arr[j]>arr[j+1]){
                swap(&arr[j+1], &arr[j]);
            }
        }
    }
}

void test(int arr[], int n){
    bubble_sort(arr, n);
    printf("Sorted array : ");
    for(int i = 0; i < n; i++){
        printf("%d ", arr[i]);
    }
    printf("\n");
    printf("_________________________\n");
}

int main(){
    int arr[5] = {11, 13, 15, 1, 2};
    test(arr, 5);
    return 0;
}