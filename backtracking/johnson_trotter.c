#include <stdio.h>
#include <stdlib.h>

//first permutation should be sorted always

void init_direction_array(int direction[], int n){
    for(int i = 0; i<n; i++){
        direction[i] = 1; //initially all are pointing to the left
    }
}

int get_largest_mobile_element(int direction[], int n, int A[]){
    //find out the largest mobile element (any element which points to another element less than it)
    //among all mobile elements, pick the largest
    //this is NOT: among the max elements u get pick the largest one which is also mobile

    int mobile_index = -1;

    for(int i = 0; i<n; i++){
        if(direction[i] == 0 && i!=n-1 && A[i+1]<A[i]){
            if(mobile_index == -1 || A[i] > A[mobile_index]){
                mobile_index = i;
            }
        }
        else if(direction[i] == 1 && i!=0 && A[i-1]<A[i]){
            if(mobile_index == -1 || A[i] > A[mobile_index]){
                mobile_index = i;
            }
        }
    }
    return mobile_index;
}

void swap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
    return;
}

void print_permutation(int A[], int n){
    for(int i = 0; i<n; i++){
        printf("%d ", A[i]);
    }
    printf("\n");
}

void johnson_trotter(int A[], int n){
    //direction array
    int direction[n]; //right=0, left=1

    //when we start for the first time, everything points to left, so direction array = {1}
    init_direction_array(direction, n);
    
    //find out the largest mobile element (any element which points to another element less than it)
    //swap the mobile element with the element it points to, and reverse direction of all the elements greater than it

    print_permutation(A, n); //to print very first permutation which is the sorted array itself
    int largest_mobile_pos = get_largest_mobile_element(direction, n, A);
    do {
        int largest_mobile_element = A[largest_mobile_pos];
        if(direction[largest_mobile_pos] == 0){
            swap(&A[largest_mobile_pos], &A[largest_mobile_pos+1]); //swap elements
            swap(&direction[largest_mobile_pos], &direction[largest_mobile_pos+1]); //swap their directions too
        }
        else if(direction[largest_mobile_pos] == 1){
            swap(&A[largest_mobile_pos], &A[largest_mobile_pos-1]); //swap elements
            swap(&direction[largest_mobile_pos], &direction[largest_mobile_pos-1]); //swap their directions too 
        }

        for(int i = 0; i<n; i++){
            if(A[i] > largest_mobile_element){
                if(direction[i] == 0) direction[i] = 1;
                else if(direction[i] == 1) direction[i] = 0;
            }
        }
        print_permutation(A, n);
        largest_mobile_pos = get_largest_mobile_element(direction, n, A);
    } while(largest_mobile_pos >= 0);
}

int main(){
    int A[] = {1,2,3,4};
    johnson_trotter(A, 4);
    return 0;
}