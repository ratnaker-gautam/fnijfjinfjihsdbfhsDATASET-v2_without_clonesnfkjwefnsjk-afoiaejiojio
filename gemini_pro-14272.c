//GEMINI-pro DATASET v1.0 Category: Educational ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

int main() {
    char str[MAX_LEN];
    int len, i, j, k;

    printf("Enter a string: ");
    fgets(str, MAX_LEN, stdin);

    len = strlen(str);

    // create a 2D array to store the longest palindromic substrings
    int dp[len][len];

    // initialize the dp array
    for (i = 0; i < len; i++) {
        for (j = 0; j < len; j++) {
            dp[i][j] = 0;
        }
    }

    // populate the dp array
    for (i = 0; i < len; i++) {
        dp[i][i] = 1;
    }
    for (i = 0; i < len - 1; i++) {
        if (str[i] == str[i + 1]) {
            dp[i][i + 1] = 1;
        }
    }
    for (k = 3; k <= len; k++) {
        for (i = 0; i < len - k + 1; i++) {
            j = i + k - 1;
            if (str[i] == str[j] && dp[i + 1][j - 1] == 1) {
                dp[i][j] = 1;
            }
        }
    }

    // find the longest palindromic substring
    int max_len = 0;
    int start = 0;
    int end = 0;
    for (i = 0; i < len; i++) {
        for (j = 0; j < len; j++) {
            if (dp[i][j] == 1 && j - i + 1 > max_len) {
                max_len = j - i + 1;
                start = i;
                end = j;
            }
        }
    }

    // print the longest palindromic substring
    printf("The longest palindromic substring is: ");
    for (i = start; i <= end; i++) {
        printf("%c", str[i]);
    }
    printf("\n");

    return 0;
}