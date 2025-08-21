//Falcon-180B DATASET v1.0 Category: Educational ; Style: Donald Knuth
#include <stdio.h>

/* Knuth-Morris-Pratt string matching algorithm */
void compute_failure_function(char *pattern, int m, int *failure) {
    int j = 0;
    failure[0] = -1;
    while (j < m - 1) {
        if (pattern[j] == pattern[m - 1]) {
            j++;
            failure[j] = m - 1;
        } else {
            if (j > 0) {
                j = failure[j - 1] + 1;
            } else {
                j++;
            }
        }
    }
}

/* Search for pattern in text using KMP algorithm */
int kmp_search(char *text, char *pattern, int n, int m) {
    int i = 0, j = 0;
    int failure[m];
    compute_failure_function(pattern, m, failure);
    while (i < n) {
        if (pattern[j] == text[i]) {
            i++;
            j++;
        }
        if (j == m) {
            return i - m;
        }
        if (i < n && pattern[j]!= text[i]) {
            if (j > 0) {
                j = failure[j - 1] + 1;
            } else {
                i++;
            }
        }
    }
    return -1;
}

int main() {
    char text[] = "ABCDABDABCDABDE";
    char pattern[] = "ABDABCDABDE";
    int n = strlen(text);
    int m = strlen(pattern);
    int result = kmp_search(text, pattern, n, m);
    if (result!= -1) {
        printf("Pattern found at position %d\n", result);
    } else {
        printf("Pattern not found\n");
    }
    return 0;
}