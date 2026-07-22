#include <stdio.h>

void test(); //declaration

void toh(int n, char src, char dest, char aux){
    if(n < 1){
        return;
    }
    if(n==1){
        printf("Move 1 disk from %c to %c\n", src, dest);
        return;
    }
    toh(n-1, src, aux, dest);
    printf("Move 1 disk from %c to %c\n", src, dest);
    toh(n-1, aux, dest, src);
}

int main(){
    test();
    return 0;
}

void test(){
    for(int i = 0; i<4; i++){
        printf("\nFor n = %d:\n\n", i);
        toh(i, 'A', 'C', 'B');
    }
}