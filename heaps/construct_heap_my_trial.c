#include <stdio.h>
#include <stdlib.h>

void swap(int* a, int* b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

void construct_heap(int H[]){
    //k is parent pos
    //H is the array given
    //indexing starts from 1. 
    //0th pos filled with no of numbers, that's why i didnt pass n here.
    
    int n = H[0];

    int j = 0;
    int lc;
    int rc;

    //if j is in last level that means that j >= n/2+1
    for(int k = n/2; k>0; k--){
        lc = 2*k;
        j = lc;
        if(lc != n){ //then that means right child exists for k
            rc = j+1;
            if(H[rc] > H[lc]){
                j = j+1; //then my chosen child is right child, not left
            }
            //else if lc is greater than rc then keep j as is. that is ur chosen child
        }
        if(H[k] < H[j]){
            swap(&H[k], &H[j]);
            if(j <= n/2){ //if children are not leaf nodes
                //swap unsafe
                k = j+1;
                //repeat the same thing for this new k
            }
        }
    }
}

int main(){
    int H[] = {6, 2, 9, 8, 6, 5, 7};
    construct_heap(H);
    for(int i = 1; i<=H[0]; i++){
        printf("%d ", H[i]);
    }
    printf("\n");
    return 0;
}