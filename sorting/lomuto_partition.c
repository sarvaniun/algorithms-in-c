#include <stdio.h>

/*
You remember we did the hoare's algorithm for quick sort to find the split position?
This method is lomuto partition method. 
3 regions => S, Q, Unexplored
pivot = A[l];
initially,
l-<-0 
s<-l
i<-l+1
so i is initally from l+1 to n-1

S from l+1 to s
G from s+1 to i-1
Unexplored from i to n-1
*/

void print_array(int A[], int l, int r){
    for(int i = l; i<=r; i++){
        printf("%d ", A[i]);
    }
    printf("\n");
}

void swap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

int lomuto_partition(int A[], int l, int r){
    int pivot = A[l];
    int s = l;
    int i = l+1;

    while(i != r){
        if(A[i] > pivot){
            i++; //extend the G region by doing i++ so u include the ith element at the end of the G region
        }
        else if(A[i] <= pivot){
            s = s+1; //extend the S region, but u engulfed the wrong number, u engulfed from G area
            swap(&A[s], &A[i]); //so swap that with the ith index number which u were supposed to engulf instead
            i++; //and increment the G region so essentially u took the number at the start of the G region and put it at the end
            //and the number which was supposed to be put in S region from unexplored region u put it in the right position
        }

        printf("____________________________\n");
        printf("S : ");
        print_array(A, l+1, s);
        printf("G : ");
        print_array(A, s+1, i-1);
        printf("Unexp: ");
        print_array(A, i, r);
        printf("____________________________\n");

    }
    swap(&A[s], &A[l]);
    return s;
}

int main(){
    //int A[] = {4,1,10,8,7,12,9,2,15};
    int A[] = {2,3,1,4};
    int n = 4;
    int s = lomuto_partition(A, 0, n-1);
    printf("The split position is index %d which contains the pivot value %d\n",s, A[s]);
    print_array(A, 0, n-1);
    return 0;
}