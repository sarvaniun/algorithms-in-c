#include <stdio.h>
#include <string.h>

int naive_string_matching_last_occurence(char text[], char pattern[], int m, int n){
    for(int i = n-m; i>=0; i--){
        int j = 0;
        while(j <= m-1 && text[i+j] == pattern[j]){
            j++;
        }
        if(j == m){
            printf("Last occurence of '%s' in '%s' was found at index %d.\n",pattern, text, i);
            return i;
        }
    }
    return -1;
}

int main(){
    char text[] = "This is DAA Class, my DAA teacher is teaching.";
    char pattern[] = "DAA";
    int index = naive_string_matching_last_occurence(text, pattern, strlen(pattern), strlen(text));
    return 0;
}