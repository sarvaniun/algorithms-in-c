#include <stdio.h>
#include <stdlib.h>

void swap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

void reverse(int A[], int start, int end){ //start and end are indices
    while(start < end){
        swap(&A[start], &A[end]);
        start++;
        end--;
    }
}

int get_i(int A[], int n){
    for(int x = n-2; x>=0; x--){
        if(A[x] < A[x+1]){
            return x;
        }
    }
    return -1;
}

void print_permutation(int A[], int n){
    for(int i = 0; i<n; i++){
        printf("%d ", A[i]);
    }
    printf("\n");
}

void lex_permute(int A[], int n){
    int i = -1;
    print_permutation(A, n);
    while((i = get_i(A, n)) >= 0){ //find the farthest pair ai, ai+1 
        int j = -1;
        for(int x = n-1; x>=i+1; x--){ //find the farthest aj greater than ai
            if(A[x] > A[i]){
                j = x;
                break;
            }
        }

        swap(&A[i], &A[j]); //swap ai and aj
        reverse(A, i+1, n-1); //reverse the array from i+1 th index to the end(n-1)
        print_permutation(A, n); //print the resulting permutation
    }
}

int main(){
    int A[] = {1,2,3};
    lex_permute(A, 3);
    return 0;
}