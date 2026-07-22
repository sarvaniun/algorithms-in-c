#include <stdio.h>

int expo(int a, int n){
    if(n==1){
        return a;
    }
    return a * expo(a, n-1);
}

int main(){
    printf("Answer: %d\n", expo(5, 2));
    printf("Answer: %d\n", expo(5, 3));
    return 0;
}