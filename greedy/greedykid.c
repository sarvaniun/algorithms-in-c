#include <stdio.h>

void sortAsc(int arr[], int n) {
    // Write your code here
    //using optimized bubble sort here...
    for(int i = 0; i < n-1; i++){
        int minswaps = 0;
        for(int j = 0; j < n-i-1; j++){
            if(arr[j] > arr[j+1]){
                //swap
                minswaps++;
                int temp = arr[j+1];
                arr[j+1] = arr[j];
                arr[j] = temp;
            }
        }
        if(minswaps == 0){
            break;
        }
    }
}

int assignCookies(int g[], int n, int s[], int m, int matched_g[], int matched_s[]) {
    // Write your code here
    int gp = 0; 
    int sp = 0;
    int i = 0; //to store result
    while(gp < n && sp < m){
        //for each child
        if(s[sp] >= g[gp]){ //if the child is satisfied
            //move both ptrs forward
            matched_g[i] = g[gp];
            matched_s[i] = s[sp];
            sp++;
            gp++;
            i++; //for result storing
        }
        else if(s[sp] < g[gp]){
            sp++;
        }
    }
    return i;
}

int main() {
    int n;
    scanf("%d", &n);
    int g[n];
    for(int i = 0; i < n; i++) scanf("%d", &g[i]);

    int m;
    scanf("%d", &m);
    int s[m];
    for(int i = 0; i < m; i++) scanf("%d", &s[i]);

    sortAsc(g, n);
    sortAsc(s, m);

    for(int i = 0; i < n; i++) printf("%d ", g[i]);
    printf("\n");
    for(int i = 0; i < m; i++) printf("%d ", s[i]);
    printf("\n");

    int matched_g[n], matched_s[m];
    int result = assignCookies(g, n, s, m, matched_g, matched_s);

    for(int i = 0; i < result; i++)
        printf("Child greed %d assigned cookie %d\n", matched_g[i], matched_s[i]);
    printf("%d\n", result);

    return 0;
}