#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char* longestCommonPrefix(char** strs, int strsSize) {
    char* prefix = (char*)malloc(sizeof(char)*1000);
    prefix[0] = '\0';
    int min_length = strlen(strs[0]);
    for(int i = 0; i < strsSize; i++){
        int len = strlen(strs[i]);
        if(len < min_length){
            min_length = len;
        }
    }
    //got min length now
    for(int i = 0; i < min_length; i++){
        char c = strs[0][i];
        for(int j = 1; j < strsSize; j++){
            if(c != strs[j][i]){
                return prefix;
            }
        }
        char str[2];
        str[0] = c;
        str[1] = '\0';
        strcat(prefix, str);
    }
    return prefix;
}

int main(){
    char* strs[] = {"flower", "flow", "flight"};
    int strsSize = 3;
    char* prefix = longestCommonPrefix(strs, strsSize);
    printf("Prefix: %s\n", prefix);
    return 0;
}