#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//generate 2 tables : BCST, GCST
void generate_bcst(int BCST[], char pattern[], int m){
    //init BCST
    for(int i = 0; i < 27; i++){
        BCST[i] = m;
    }

    int count = m;
    for(int i = 0; i <= m-2; i++){
        if(pattern[i] != '_'){
            BCST[pattern[i] - 'A'] = --count;
        } else {
            BCST[26] = --count;
        }
    }
}

void construct_lps_array(int LPS[], char pattern[], int m){
    LPS[0] = 0;
    int i = 1;
    int len = LPS[i-1];

    while(i < m){
        if(pattern[i] == pattern[len]){
            len++;
            LPS[i] = len;
            i++;
        } else if((pattern[i] != pattern[len]) && len == 0){
            //nothing was matching earlier, nothing matching now also
            LPS[i] = 0;
            i++;
        } else if((pattern[i] != pattern[len]) && len > 0){
            len = LPS[len-1];
        }
    }
}

void generate_gsst(int GSST[], char pattern[], int m){
    int LPS[m];
    construct_lps_array(LPS, pattern, m);
    /*
    Rule 1: find out one more occurence of the matching suffix anywhere else in the given pattern.
    if multiple occurences, take the rightmost one. 
    */
    int len_ms = 1; //length of matching suffix
    while(len_ms <= m){
        char* suffix = (char*)malloc((sizeof(char)*len_ms)+1); //extra one for null character termination
        for(int i = 0; i < len_ms; i++){
            suffix[i] = pattern[m-len_ms+i];
        }
        suffix[len_ms] = '\0';

        //got suffix now
        //of len_ms. 
        //for this suffix, index in GSST is len_ms-1.
        //for this particular suffix, find one more occurence, right most occurence. 
        char suffix_preceded;
        if(len_ms == m){
            suffix_preceded = ' ';
        } else {
            suffix_preceded = pattern[m-len_ms-1];
        }
        int index_of_occurence = -1; //not found yet
        for(int i = m-len_ms-1; i > 0; i--){
            int j = 0;
            while(j <= len_ms-1 && pattern[i+j] == suffix[j]){
                j++;
            }
            if(j == len_ms && pattern[i-1] != suffix_preceded){
                index_of_occurence = i;
                break;
            }
            //else either mismatch occured or the occurence is preceded by same symbol. 
            //move window. here, slide to left. 
        }
        if(index_of_occurence != -1){
            GSST[len_ms-1] = (m-len_ms)-index_of_occurence;
        }
        else{
            //rule 1 failed. index = -1. Couldn't find one more occurence of the matching suffix anywhere in the string
            //rule 2 applicable now
            //so, find longest prefix equal to suffix. Find the difference between the two occurences. 
            int l = len_ms;
            while(LPS[m-1] != l && l > 0){
                l--;
            }
            if(l == 0){
                GSST[len_ms-1] = m;
            } else if(LPS[m-1] == l){
                GSST[len_ms-1] = m-l;
            }
        }
        len_ms++;
        free(suffix);
    }
}

int boyer_moore(char text[], char pattern[], int n, int m, int BCST[], int GSST[]){
    int i = 0;
    while(i <= n-m){
        //keep track of ending position of text window (n-1-m+1+1 = n-m+1 windows)
        int j = m-1;
        int k = 0; //no. of matched characters
        while(j >= 0 && text[i+j] == pattern[j]){
            k++;
            j--;
        }
        if(k == m){
            return i;
        }
        //mismatch occured
        //probe BCST with bad character in the text
        int final_shift;
        int gsst_shift;
        int bcst_shift;

        char bad_char = text[i+j];
        if(bad_char != '_'){
            bcst_shift = BCST[bad_char-'A'] - k;
        } else if(bad_char == '_'){
            bcst_shift = BCST[26] - k;
        }

        if(bcst_shift < 1){
            bcst_shift = 1;
        }
        //probe gsst with the matched suffix length
        if(k > 0){
            int gsst_shift = GSST[k-1];
            final_shift = (bcst_shift > gsst_shift) ? bcst_shift : gsst_shift;
        } else if (k == 0){
            final_shift = bcst_shift;
        }
        
        i = i+final_shift;   
    }
    return -1;
}

struct Test {
    char text[200];
    char pattern[100];
    int expected;
};

int main() {

    struct Test tests[] = {

        // ===== BASIC TESTS =====
        {"HELLOWORLD",               "WORLD",       5},
        {"HELLOWORLD",               "HELLO",       0},
        {"HELLOWORLD",               "XYZ",        -1},

        {"ABCDEFGHIJKNEW",           "KNEW",       10},
        {"KNEWABCDEFGHIJ",           "KNEW",        0},

        {"BAOBAB",                   "BAOBAB",      0},

        {"BAOBAB",                   "B",           0},
        {"BAOBAB",                   "O",           2},
        {"BAOBAB",                   "Z",          -1},

        {"AAAAAAAAAA",               "AAAA",        0},

        {"AAAAAAAAAAAAAAAAAAAB",     "AAAB",       16},

        {"ABABABABABAB",             "ABAB",        0},

        {"BANANANA",                 "ANANA",       1},

        {"BESS_KNEW_ABOUT_BAOBABS",  "BAOBAB",     16},

        {"AAAAAAAAAAAAAAAAAB",       "AAAAAAAB",   10},

        {"AAAAAAAAAAAAAAAAAA",       "AAAAB",      -1},

        {"ABAAABCD",                 "ABC",         4},

        {"MISSISSIPPI",              "ISSIP",       4},

        {"ANPANMAN",                 "ANMAN",       3},

        {"ABABABABABABABABABAB",     "BABAB",       1},

        {"CAT",                      "CATERPILLAR",-1},

        {"ZZZZZZZZZZZZ",             "ABC",        -1},

        {"ABCABCABCABC",             "ABC",         0},

        {"ABCDABCABCDABCDABDE",      "ABCDABD",    11},

        // ===== UNDERSCORE TESTS =====
        {"_",                        "_",           0},
        {"A",                        "_",          -1},
        {"_",                        "A",          -1},

        {"A_A_A_",                   "_A_",         1},
        {"__A__",                    "__",          0},
        {"___",                      "___",         0},

        {"BAOBAB_",                  "BAOBAB_",     0},
        {"___BAO___",                "BAO",         3},

        // ===== REPEATED CHARACTER TESTS =====
        {"AAAAAA",                   "AAA",         0},
        {"AAAAAA",                   "AAAAA",       0},
        {"AAAAAA",                   "AAAB",       -1},

        {"BAAAAAAAB",                "AAAB",        5},
        {"BAAAAAAAB",                "AAAA",        1},

        {"ZZZZZZZZZZ",               "ZZZZ",        0},
        {"ZZZZZZZZZZ",               "ZZZZZ",       0},

        // ===== OVERLAPPING MATCH TESTS =====
        {"ABABABA",                  "ABABA",       0},
        {"ABABABA",                  "BABA",        1},
        {"ABABABA",                  "ABAAB",      -1},

        {"ANANANANAN",               "NANANA",      1},

        // ===== SINGLE CHARACTER TESTS =====
        {"ABCDEF",                   "F",           5},
        {"ABCDEF",                   "G",          -1},

        // ===== PATTERN LONGER THAN TEXT =====
        {"A",                        "AA",         -1},
        {"AB",                       "ABC",        -1},

        // ===== GSST STRESS TESTS =====
        {"MISSISSIPPI",              "ISSISS",      1},
        {"MISSISSIPPI",              "SIPPI",       6},

        {"ABCABCXABCABC",            "ABCXAB",      3},
        {"ABCABCXABCABC",            "ABCYAB",     -1},
    };

    int num_tests = sizeof(tests) / sizeof(tests[0]);

    printf("\n===== BOYER-MOORE TEST SUITE =====\n\n");

    int passed = 0;
    int failed = 0;

    for(int t = 0; t < num_tests; t++) {

        int m = strlen(tests[t].pattern);
        int n = strlen(tests[t].text);

        int BCST[27];
        int GSST[m];

        generate_bcst(BCST, tests[t].pattern, m);
        generate_gsst(GSST, tests[t].pattern, m);

        int actual = boyer_moore(
            tests[t].text,
            tests[t].pattern,
            n,
            m,
            BCST,
            GSST
        );

        printf(
            "Test %-2d : %s | Expected = %-3d Got = %-3d | Pattern = %-12s | Text = %s\n",
            t + 1,
            (actual == tests[t].expected) ? "PASS" : "FAIL",
            tests[t].expected,
            actual,
            tests[t].pattern,
            tests[t].text
        );

        if(actual == tests[t].expected)
            passed++;
        else
            failed++;
    }

    printf("\n%d PASSED, %d FAILED.\n", passed, failed);

    return 0;
}