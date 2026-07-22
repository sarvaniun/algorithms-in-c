#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char * mergeAlternately(char * word1, char * word2){
    int i = 0;
    int j = 0;

    int word1_len = strlen(word1);
    int word2_len = strlen(word2);

    char* merged = (char*)malloc(sizeof(char)*(word1_len+word2_len+1));
    int merged_len = word1_len+word2_len;
    int k = 0;

    while(i < word1_len && j < word2_len){
        merged[k++] = word1[i++];
        merged[k++] = word2[j++];
    }
    if(i == word1_len){
        printf("Word 1 ended.\n");
        for(int x = j, y = k; x < word2_len && y < merged_len; x++, y++){
            merged[y] = word2[x];
        }
    } else if(j == word2_len){
        printf("Word 2 ended.\n");
        for(int x = i, y = k; x < word1_len && y < merged_len; x++, y++){
            merged[y] = word1[x];
        }
    }
    merged[merged_len] = '\0'; //null terminate the merged string
    return merged;
}

int main(){
    char word1[] = "abcd";
    char word2[] = "pq";
    printf("Merged: %s\n", mergeAlternately(word1, word2));
}