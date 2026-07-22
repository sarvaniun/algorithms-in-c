#include <stdio.h>
#include <stdlib.h>

/*
ALGORITHM mergesort(A[0...n-1]) 
    if n>1
        copy A[0...floor(n/2)-1] to B[0...floor(n/2)-1]
        copy A[floor(n/2)...n-1] to C[0...ceil(n/2)-1]
        mergesort(B)
        mergesort(C)
        merge(B, C, A)

ALGORITHM merge(B[0...p-1], C[0...q-1])
    i<-0, j<-0, k<-0
    while i<p and j<q do
        if(B[i] < C[j])
            A[k]<-B[i]
            i<-i+1
        else 
            A[k]<-C[j]
            j<-j+1
        k<-k+1
    if(i=p) //b exhausted
        copy C[j+1...q-1] to A[k...p+q-1]
    else if(j=q)
        copy B[i+1...p-1] to A[k...p+q-1]
*/

void merge(int B[], int p, int C[], int q, int A[]){
    int i = 0;
    int j = 0;
    int k = 0;

    while(i<p && j<q){
        if(B[i] <= C[j]){
            A[k] = B[i];
            i++;
        }
        else{
            A[k] = C[j];
            j++;
        }
        k++;
    }

    if(i == p){
        //b exhausted
        for(int x = j, y = k; x < q && y < (p+q); x++, y++){
            A[y] = C[x];
        }
    }
    else if(j == q){
        //c exhausted
        for(int x = i, y = k; x < p && y < (p+q); x++, y++){
            A[y] = B[x];
        }
    }
}

void print_array(int A[], int n){
    for(int i = 0; i<n; i++){
        printf("%d ", A[i]);
    }
    printf("\n");
}

void merge_sort(int A[], int n){
    int B[n/2];
    int C[(n-n/2)];
    //printf("For A : ");
    //print_array(A, n);

    if(n>1){
        for(int i = 0; i<n/2; i++){
            B[i] = A[i];
        }
        //print_array(B, n/2);
        for(int i = 0, j = n/2; i<(n-n/2) && j<n; i++, j++){
            C[i] = A[j];
        }
        //print_array(C, (n-n/2));

        merge_sort(B, n/2);
        merge_sort(C, (n-n/2));
        merge(B, n/2, C, (n-n/2), A);
    }
}

int main(){
    int A[] = {5,3,1,9,8,7,4,2};
    int n = 8;

    merge_sort(A, n);
    print_array(A, n);
    return 0;
}