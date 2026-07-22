#include <stdio.h>
#include <string.h>

int naive_string_matching(char text[], char pattern[], int m, int n){
    //searches for the first occurence of pattern in the text using pattern
    //i/p: text of n characters, pattern of m characters
    //o/p: starting index position of the first occurence of the pattern in the text
    //no. of windows = n-m+1, where n=length of text, m=length of pattern
    int comps = 0;
    for(int i = 0; i <= n-m; i++){ // i is the window starting position
        int j = 0; //j is the index position in the pattern which goes from 0 to m-1 since pattern contains n characters
        while(j <= m-1 && text[i+j] == pattern[j]){
            comps++;
            j++;
        }
        //two cases of breaking - j exceeded the m-1 limit and became m, or the text char didnt match the pattern character
        //if text character didnt match the pattern character, then slide the window by 1, i.e increment the window pos i by 1
        //else if the loop broke because of j becoming m, then it means that all the characters in the text string and the pattern string matched, and hence, pattern found
        //and if pattern found, the starting pos of the window is i, so u return that index. 
        if(j == m){
            printf("First occurence of '%s' was found at index %d in '%s'.\n", pattern, i, text);
            return i;
        }
    }
    return -1;
}

int main(){
    char text[] = "THERE_IS_MORE_TO_LIFE_THAN_INCREASING_ITS_SPEED";
    char pattern[] = "CREASING";
    int index = naive_string_matching(text, pattern, strlen(pattern), strlen(text));
    return 0;
}