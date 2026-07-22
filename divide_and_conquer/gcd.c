#include <stdio.h>
#include <stdlib.h>

int gcd(int m, int n){
    if(n == 0){
        return m;
    }
    return gcd(n, m%n);
}

int main(){
    printf("GCD of 12 & 64 is : %d\n", gcd(12,64));
}