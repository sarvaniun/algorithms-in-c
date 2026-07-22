#include <stdio.h>
#include <stdbool.h>

int deleteFromHeap(int H[], int n){
    int deleted = H[1];
    H[1] = H[n];
    n = n-1;
    int k = 1;
    int v = H[k];
    bool heap = false;
    while(!heap && 2*k <= n){ //j is chosen child. 2*k is j. if j <= n that means lc exists...rc may or may not. lc definitely does. so while left child exists...
        int j = 2*k;
        if(j < n){
            //both lc and rc exist. rc doesnt exist only if 2k == n or j == n.
            if(H[j] < H[j+1]){
                j = j+1;
            }
        }
        if(v >= H[j]){
            heap = true;
        }
        else if(v < H[j]){
            H[k] = H[j];
            k = j;
        }
    }
    H[k] = v;
    return deleted;
}

int main(){
    int heap[] = {0, 50, 30, 40, 10, 20, 35, 25};
    int n = 7; // number of elements (ignore index 0)

    printf("%d \n", deleteFromHeap(heap, n));
    return 0;
}