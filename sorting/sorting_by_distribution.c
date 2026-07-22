#include <stdio.h>

void p(char* name, int arr[], int n){
    printf("%s = ", name);
    for(int i = 0; i < n; i++){
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void sorting_by_distribution_counting(int A[], int B[], int n){
    //ADT: input enhancement
    //init count array with 0.
    //get counts and put in the count array
    //get cumulative counts and put in count array
    //put the elements in the right position in the output array
    //go from right to left; keep track of the ending 
    //We keep track of the ending only because it is easier to accumulate the cumulative count, nothing else.

    //find out u and l first
    int u = A[0];
    int l = A[0];
    p("A", A, n);
    for(int i = 1; i<n; i++){
        //for i = 1 to n-1
        if(A[i] > u){
            u = A[i];
        }
        if(A[i] < l){
            l = A[i];
        }
    }
    printf("u : %d, l = %d \n", u, l);

    //now l and u are found
    //init count array
    int count[u-l+1];
    for(int i = 0; i<(u-l+1); i++){
        //for i = 0 to u-l
        count[i] = 0;
    }
    p("count", count, u-l+1);

    
    //find count for each of the elements
    for(int i = n-1; i>=0; i--){
        int j = A[i] - l; //index position in the count array
        (count[j])++;
        //say A[i] = 13, l = 11, then j = 13-11 = 2. Correct. at index 2 in the count array u increment the count 
    }   
    
    //find the cumulative count for each of the elements
    for(int i = 1; i < (u-l+1); i++){
        count[i] = count[i]+count[i-1];
    }

    //cumulative counts act as the end positions in the array
    //end position acts as slot number
    //index in the output array = slot number - 1
    //slot number is basically the count of the element
    //you start reading from right to left, and for each element, you go to the corresponding entry in the count table
    //there, you get the slot number
    //from there u find index, and in that index, you insert the element
    for(int i = n-1; i >= 0; i--){
        int j = A[i] - l; //index position in the count array, not in the output array
        B[count[j]-1] = A[i]; //very imp and fundamental line
        count[j]--; //decr count   
    }
    
    p("Output", B, n);
    printf("\n");
}

//#define ELEMENT_COUNT(x) (sizeof(x) / sizeof(x[0]))
#define N_SIZE 5

int main(){
    int A[N_SIZE] = {0, -1, 0, -1, 0};
    int B[N_SIZE];
    sorting_by_distribution_counting(A, B, N_SIZE);
    return 0;
}