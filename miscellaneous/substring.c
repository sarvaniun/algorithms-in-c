#include <stdio.h>
#include <string.h>

void fillDP(char *s, int slen, char dict[][21], int k,
            int dp[], int parent[]) {
    // Write your code here
    dp[0] = 1; //always
    int last_one = 0;
    char substr[slen+1];
    int j = 0;
    for(int i = 1; i <= slen; i++){
        for(int j = 0; j < i; j++){
            if(dp[j] == 1){
                strncpy(substr, s+j, i-j);
                substr[i-j] = '\0';
                //printf("%s\n", substr);
                int found = 0; //substr in dict or not
                for(int x = 0; x < k; x++){
                    if(strcmp(substr, dict[x]) == 0){
                        found = 1;
                        break;
                    }
                }
                if(found){
                    dp[i] = 1;
                    parent[i] = j;
                    break;
                }
            }
        }
    }
}

int main() {
    char s[101];
    scanf("%s", s);
    int slen = strlen(s);

    int k;
    scanf("%d", &k);
    char dict[20][21];
    for(int i = 0; i < k; i++) scanf("%s", dict[i]);

    int dp[101], parent[101];
    for(int i = 0; i <= slen; i++) { dp[i] = 0; parent[i] = -1; }

    fillDP(s, slen, dict, k, dp, parent);

    for(int i = 0; i <= slen; i++) {
        printf("%d", dp[i]);
        if(i < slen) printf(" ");
    }
    printf("\n");

    if(dp[slen]) {
        printf("YES\n");
        char words[101][101];
        int wcount = 0;
        int i = slen;
        while(i > 0) {
            int j = parent[i];
            int wlen = i - j;
            for(int x = 0; x < wlen; x++) words[wcount][x] = s[j + x];
            words[wcount][wlen] = '\0';
            wcount++;
            i = j;
        }
        for(int i = wcount - 1; i >= 0; i--) {
            printf("%s", words[i]);
            if(i > 0) printf(" ");
        }
        printf("\n");
    } else {
        printf("NO\n");
    }

    return 0;
}