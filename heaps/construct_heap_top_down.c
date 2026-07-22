#include <stdio.h>

void swap(int* a, int* b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

void heapTopDown(int H[]){
    for(int c = 2; c <= H[0]; c++){
        int p = c/2;
        int curr = c;
        while(p >= 1 && H[p] < H[curr]){
            swap(&H[p], &H[curr]);
            curr = p;
            p = curr/2;
        }
    }
}

int main(){
    int H[] = {7, 1, 8, 6, 5, 7, 3, 4};
    heapTopDown(H);
    for(int i = 1; i<=H[0]; i++){
        printf("%d ", H[i]);
    }
    printf("\n");
    return 0;
}