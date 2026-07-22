#include <stdio.h>
#include <stdbool.h>

void heapBottomUp(int H[]){
    //H[0] contains n
    int n = H[0];

    for(int i = n/2; i >= 1; i--){ //parent index starts from n/2 and goes all the way upto 1
        int k = i; //parent index u store here
        int v = H[k]; //value of parent

        bool heap = false; //heap prop not yet satified for this node(assumption)
        while(!heap && (2*k)<=n){ //while it isnt a heap for the current parent node and it has a left child for sure (rc we dont know, may or may not)
            int j = 2*k; //left child index 
            if(j < n){ //if it is less than n but not equal to n, then both rc and lc exist. if j == n then rc doesnt exist
                //has both left and right child
                if(H[j] < H[j+1]){ 
                    j = j+1; //if right child is larger then make it the chosen child by choosing that index as j
                }
            }
            if(v >= H[j]){
                heap = true;
            }
            else{
                H[k] = H[j]; //copy the chosen child's value into the parent node
                k = j; //make that chosen child index ur new parent.
            }
        }
        H[k] = v; //when no left child, ur at leaf, then u broke out of the loop. then finally, move that parent v value into H[k]
    }
}

int main(){
    int H[] = {7, 1, 8, 6, 5, 7, 3, 4};
    heapBottomUp(H);
    for(int i = 1; i<=H[0]; i++){
        printf("%d ", H[i]);
    }
    printf("\n");
    return 0;
}