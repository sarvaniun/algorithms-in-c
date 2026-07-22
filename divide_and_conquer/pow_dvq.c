#include <stdio.h>

int expo(int a, int n){
    if(n==0){
        return 1;
    }
    else {
        int prod1 = expo(a, n/2);
        int prod2 = expo(a, n/2);
        int prod = prod1 * prod2;
        if(n % 2 != 0){
            prod = prod * a;
        }
        return prod;
    }
}

int main(){
    printf("Answer: %d\n", expo(5, 2));
    printf("Answer: %d\n", expo(5, 3));
    return 0;
}