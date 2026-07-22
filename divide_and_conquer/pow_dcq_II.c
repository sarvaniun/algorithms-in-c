#include <stdio.h>

int expo(int a, int n){
    if(n==0){
        return 1;
    }
    else {
        int ans = expo(a, n/2);
        ans = ans * ans;
        if(n % 2 != 0){
            ans = ans * a;
        }
        return ans;
    }
}

int main(){
    printf("Answer: %d\n", expo(5, 2));
    printf("Answer: %d\n", expo(5, 3));
    return 0;
}