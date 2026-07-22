#include <stdio.h>
#include <string.h>

void naive_string_matching_all_occurences(char text[], char pattern[], int m, int n){
    //searches for all the occurences of the given pattern in the given string
    //input: the text and pattern strings along with the pattern and text lengths which are m and n respectively
    //output: prints the starting index of all the occurences of the pattern in the string

    for(int i = 0; i <= n-m; i++){
        int j = 0;
        while( j<= m-1 && text[i+j] == pattern[j]){
            j++;
        }
        if(j == m){
            //since we have to print all occurences, we dont break once we find the occurence, we keep printing the index for all the occurences found
            printf("Index: %d\n", i);
        }
    }
}

int main(){
    //char text[] = "Sarvani is a Student. Sarvani is studying.";
    char text[] = "AAAA";
    char pattern[] = "AA";
    int index = naive_string_matching_all_occurences(text, pattern, strlen(pattern), strlen(text));
    return 0;
}