//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 100

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to find the longest common prefix of two strings
char *find_lcp(char *str1, char *str2) {
    int i, j;
    char c;

    // Find the length of the shorter string
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    if (len1 < len2) {
        len1 = len2;
        str2 = str2 + len1 - len2;
    }

    // Find the longest common prefix
    for (i = 0, j = 0; i < len1 && j < len2;) {
        c = str1[i];
        if (c == str2[j]) {
            i++;
            j++;
        } else {
            break;
        }
    }

    // Return the longest common prefix
    char *lcp = str1;
    for (; i < len1; i++) {
        c = str1[i];
        if (c != lcp[j]) {
            break;
        }
        j++;
    }
    lcp[j] = '\0';
    return lcp;
}

int main() {
    char str1[] = "The quick brown fox";
    char str2[] = "The lazy dog";

    // Reverse the first string
    reverse_string(str1);

    // Find the longest common prefix of the two strings
    char *lcp = find_lcp(str1, str2);

    // Print the longest common prefix
    printf("%s\n", lcp);

    return 0;
}