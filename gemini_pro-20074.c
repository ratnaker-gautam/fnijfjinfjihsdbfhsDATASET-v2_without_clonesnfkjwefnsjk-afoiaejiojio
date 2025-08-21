//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#define MAX_LEN 100

// Function to search for a pattern in a string
int strstr_multi(char *str, char *pattern, int n) {
    int i, j, k;
    int len_str = strlen(str);
    int len_pattern = strlen(pattern);

    // Check if the pattern is longer than the string
    if (len_pattern > len_str) {
        return -1;
    }

    // Iterate over the string
    for (i = 0; i <= len_str - len_pattern; i++) {
        // Check if the current character matches the first character of the pattern
        if (str[i] == pattern[0]) {
            // Iterate over the pattern
            for (j = 1; j < len_pattern; j++) {
                // Check if the current character of the string matches the current character of the pattern
                if (str[i + j] != pattern[j]) {
                    break;
                }
            }

            // If we have reached the end of the pattern, then we have found a match
            if (j == len_pattern) {
                return i;
            }
        }
    }

    // If we have not found a match, then return -1
    return -1;
}

// Function to test the strstr_multi function
int main() {
    char *str = "Hello, world!";
    char *pattern = "world";
    int n = strlen(str);

    // Search for the pattern in the string
    int index = strstr_multi(str, pattern, n);

    // Print the index of the first occurrence of the pattern
    printf("The first occurrence of the pattern '%s' in the string '%s' is at index %d\n", pattern, str, index);

    return 0;
}