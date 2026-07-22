#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void construct_lps_array(char pattern[], int m,int LPS[]){
    LPS[0] = 0;
    int i = 1;
    int len = LPS[i-1];
    while(i < m){
        if(pattern[len] == pattern[i]){
            len++;
            LPS[i] = len;
            i++;
        } else if((pattern[len] != pattern[i]) && len == 0){
            //nothing matching before this, nothing matching now also.
            LPS[i] = 0;
            i++;
        } else if((pattern[len] != pattern[i] && len > 0)){
            //something was matching before, this char has failed. 
            //pattern [i-len .. i-1] is matching with pattern [0 .. len-1]
            len = LPS[len-1];
        }
    }
}

int kmp_string_matching(char text[], int n, char pattern[], int m){
    int LPS[m];
    construct_lps_array(pattern, m, LPS);

    int i = 0;
    int j = 0;

    while(i < n){
        if(text[i] == pattern[j]){
            i++;
            j++;

            if(j == m){
                return i-j;
            }
        } else {
            //mismatch occured
            if(j != 0){
                j = LPS[j-1];
            } else {
                i++;
            }
        }
    }
    return -1;
}

int main(){
    char text[] = "HELLO BOBBIE, MELISA, AND MARGOT!";
    char pattern[] = "BOBBIE";

    int index = kmp_string_matching(text, strlen(text), pattern, strlen(pattern));;
    if(index != -1){
        printf("Found at index %d\n", index);
    } else {
        printf("Not found!\n");
    }
    return 0;
}