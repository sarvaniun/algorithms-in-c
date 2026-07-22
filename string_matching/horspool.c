#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE 128

char shiftTable[SIZE];// since alphaset consists of A-Z, underscore(_)

void init_table(int m){ //m is pattern length
    for(int i = 0; i< SIZE; i++){
        shiftTable[i] = m;
    }
}

void init_shift_table(char pattern[], int m){
    //pattern length is given, pattern is given, u should find the proper shift table
    init_table(m);
    for(int i = 0; i < m-1; i++){
        //pattern index goes from 0 to m-1, but we do for 0 to m-2 only
        shiftTable[pattern[i] - 'A'] = (m-1)-i;
    }
    //if repeating occurences are there then the rightmost one is kept in the shift table
}

int horspool_matching(char text[], int n, char pattern[], int m){
    init_shift_table(pattern, m);
    int i = m-1; //ending of first window
    //go from right to left, and compare
    //whichever is at the last position u compare
    //if some matching, all matching, none matching - dont care. still go to the last element in the text window
    while(i <=  n-1){ //i is the ending position of k-1
        int k = 0; //initially the number of chars matching = 0 for the current window
        while(k <= m-1 && pattern[m-1-k] == text[i-k]){
            k = k+1;
        }
        if(k == m){
            //pattern found
            return i-m+1; //return index of starting of the window is i-(m-1) = i-m+1
        }
        else{
            i = i + shiftTable[text[i]-'A'];
        }
    }
    return -1;
}

int main(){
    char text[] = "SARVANI_IS_A_GOOD_STUDENT";
    char pattern[] = "VANI";
    int n = strlen(text);
    int m = strlen(pattern);
    printf("index = %d\n", horspool_matching(text, n, pattern, m));
    return 0;
}