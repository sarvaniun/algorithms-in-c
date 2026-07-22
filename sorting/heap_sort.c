#include <stdio.h>
#include <stdbool.h>

int deleteFromHeap(int H[], int n){
    int deleted = H[1];
    H[1] = H[n];
    n = n-1;
    int k = 1;
    int v = H[k];
    bool heap = false;
    while(!heap && 2*k <= n){
        int j = 2*k;
        if(j < n){
            //both lc and rc exist
            //choose the larger among them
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

void heap_sort(int heap[], int n){
    int sorted[n+1];
    sorted[0] = 0;
    int temp_n = n;
    for(int i = 1; i <= n; i++){
        sorted[i] = deleteFromHeap(heap, temp_n);
        temp_n = temp_n - 1;
    }
    for(int i = 1; i<=n; i++){
        heap[i] = sorted[i];
    }
}

int main(){
    int heap[] = {0, 50, 30, 40, 10, 20, 35, 25};
    int n = 7; // number of elements (ignore index 0)
    heap_sort(heap, n);
    for(int i = 1; i<=n; i++){
        printf("%d ", heap[i]);
    }
    printf("\n");
    return 0;
}