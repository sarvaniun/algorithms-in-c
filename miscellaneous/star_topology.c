#include <stdio.h>
#include <stdlib.h>

int check_star(int n, int A[n][n]){
    int degree[n];

    for(int i = 0; i<n; i++){
        degree[i] = 0;
    }

    for(int i = 0; i<n; i++){
        for(int j = 0; j<n; j++){
            degree[i] = degree[i] + A[i][j];
        }
    }

    int centerCount = 0;
    int centerNode;
    for(int i = 0; i<n; i++){
        if(degree[i] <= 0){
            return -1;
        }
        if(degree[i] == n-1){
            centerNode = i;
            centerCount++;
        }
    }

    if(centerCount != 1) return -1;

    for(int i = 0; i<n; i++){
        if(i == centerNode) continue;

        if(degree[i] != 1){
            return -1;
        }
    }

    return 1;
}

int main(){
    return 0;
}