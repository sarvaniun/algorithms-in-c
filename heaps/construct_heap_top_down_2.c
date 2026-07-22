#include <stdio.h>

void heapTopDown(int A[], int n){
    int H[n+1];
    int count = 0;
    for(int i = 0; i<n; i++){
        int key = A[i];
        count++;
        H[count] = key;
        int c = count;
        while(c >= 2 && c <=n){
            p = c/2;
            if(p >= 1 && H[p]<H[c]){
                swap(H[p], H[c]);
                c = p;
            }
            else {
                break;
            }
        }
    }
}

int main(){
    return 0;
}