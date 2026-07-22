#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool isSubsequence(char* s, char* t) {
    int i = 0;
    int j = 0;

    int lens = strlen(s);
    int lent = strlen(t);

    if(lent < lens) return false;

    while(i < lens && j < lent){
        char c = s[i];
        while(j < lent && c != t[j]){
            j++;
        }
        if(j == lent) return false;
        //else it means c == t[j]
        i++;
        j++;
    }
    if(j == lent && i != lens) return false;
}

int main(){
    char s[] = "acb";
    char t[] = "ahbgdc";

    printf("%s\n", isSubsequence(s, t) ? "true": "false");
}