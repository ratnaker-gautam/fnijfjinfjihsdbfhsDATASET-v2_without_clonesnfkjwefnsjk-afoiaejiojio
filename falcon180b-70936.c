//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: Donald Knuth
#include <stdio.h>

/* Example of a C program that implements the Knuth-Morris-Pratt string matching algorithm */

int kmp(char *pat, char *txt) {
    int m = strlen(pat);
    int n = strlen(txt);
    int L[m];
    int i = 0, j = 0;

    for (i = 0; i < m; i++) {
        if (pat[i] == '*') {
            L[i] = i;
        } else {
            L[i] = -1;
        }
    }

    i = 0;
    j = 0;

    while (j < n) {
        if (pat[i] == txt[j] || pat[i] == '*') {
            i++;
            j++;
        } else {
            if (L[i - 1]!= -1) {
                i = L[i - 1] + 1;
            } else {
                j++;
            }
        }
    }

    return j - m;
}

int main() {
    char pattern[100] = "ab*c";
    char text[100] = "abcdefg";

    int index = kmp(pattern, text);

    if (index!= -1) {
        printf("Pattern found at index %d\n", index);
    } else {
        printf("Pattern not found in text\n");
    }

    return 0;
}