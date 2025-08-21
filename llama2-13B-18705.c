//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MIN_STRLEN 10
#define MAX_STRLEN 100

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    // Check for empty string
    if (*str == '\0') {
        return;
    }

    // Find the midpoint of the string
    i = strlen(str) / 2;
    j = strlen(str) - i;

    // Swap the first half and the second half
    temp = str[i];
    str[i] = str[j];
    str[j] = temp;

    // Reverse the first half
    reverse_string(str + i);

    // Reverse the second half
    reverse_string(str + j);
}

// Function to find the longest common prefix of two strings
char *find_lcp(char *str1, char *str2) {
    int i, j;
    char c;

    // Find the longest common prefix
    for (i = 0, j = 0; (c = str1[i]) != '\0' && (c = str2[j]) != '\0';) {
        if (c == str1[i]) {
            i++;
        } else {
            j++;
        }
    }

    // Return the longest common prefix
    return str1 + i;
}

int main() {
    char str1[] = "The quick brown fox jumps over the lazy dog";
    char str2[] = "The quick brown fox jumps over the lazy cat";
    char *lcp;

    // Print the original strings
    printf("Original strings:\n");
    printf("str1: %s\n", str1);
    printf("str2: %s\n", str2);

    // Find the longest common prefix
    lcp = find_lcp(str1, str2);
    printf("Longest common prefix: %s\n", lcp);

    // Reverse the strings
    reverse_string(str1);
    reverse_string(str2);

    // Print the reversed strings
    printf("Reversed strings:\n");
    printf("str1: %s\n", str1);
    printf("str2: %s\n", str2);

    return 0;
}