//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to search for a pattern in a text using the Knuth-Morris-Pratt algorithm
int KMP(const char *text, const char *pattern) {
    int n = strlen(text);
    int m = strlen(pattern);
    int *lps = malloc(sizeof(int) * m);

    // Preprocess the pattern to compute the longest proper prefix suffix (LPS) array
    computeLPSArray(pattern, m, lps);

    int i = 0;  // index for text
    int j = 0;  // index for pattern

    while (i < n) {
        if (pattern[j] == text[i]) {
            j++;
            i++;

            // If the pattern is found in the text
            if (j == m) {
                free(lps);
                return i - j;
            }
        } else {
            // Mismatch after j matches
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }

    free(lps);
    return -1;  // Pattern not found
}

// Function to compute the longest proper prefix suffix (LPS) array for a pattern
void computeLPSArray(const char *pattern, int m, int *lps) {
    int length = 0;  // length of the previous longest proper prefix suffix

    lps[0] = 0;  // LPS length for the first character is 0

    // The loop calculates LPS length for all characters of the pattern
    int i = 1;
    while (i < m) {
        if (pattern[i] == pattern[length]) {
            length++;
            lps[i] = length;
            i++;
        } else {
            // This is tricky. If the character at index 'i' of the pattern does
            // not match with the character at index 'length' in the previous longest
            // proper prefix suffix, then the LPS length for the character at index 'i'
            // becomes the LPS length for the character at index 'length' in the
            // previous longest proper prefix suffix
            if (length != 0)
                length = lps[length - 1];
            else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

int main() {
    const char *text = "ABABDABACDABABCABAB";
    const char *pattern = "ABABCABAB";

    int index = KMP(text, pattern);
    if (index == -1)
        printf("Pattern not found\n");
    else
        printf("Pattern found at index %d\n", index);

    return 0;
}