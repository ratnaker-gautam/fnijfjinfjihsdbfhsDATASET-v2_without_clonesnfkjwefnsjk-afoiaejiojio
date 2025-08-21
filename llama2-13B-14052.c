//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 1024

// Function to reverse a string
void reverse_str(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to find the first duplicate character in a string
int find_duplicate(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = 1; i < strlen(str); i++, j++) {
        if (str[i] == str[j]) {
            temp = str[i];
            str[i] = str[j];
            str[j] = temp;
            return i;
        }
    }
    return -1;
}

// Function to find the longest common prefix of two strings
int find_lcp(char *str1, char *str2) {
    int i, j;

    for (i = 0, j = 0; i < strlen(str1) && j < strlen(str2);) {
        if (str1[i] == str2[j]) {
            i++;
            j++;
        } else {
            break;
        }
    }
    return i;
}

int main() {
    char str1[] = "The quick brown fox jumps over the lazy dog";
    char str2[] = "The quick brown fox jumps over the dog";

    // Example 1: Reverse a string
    reverse_str(str1);
    printf("Reversed string: %s\n", str1);

    // Example 2: Find the first duplicate character in a string
    int dup_char = find_duplicate(str1);
    if (dup_char != -1) {
        printf("First duplicate character: %c\n", str1[dup_char]);
    } else {
        printf("No duplicate characters found\n");
    }

    // Example 3: Find the longest common prefix of two strings
    int lcp = find_lcp(str1, str2);
    printf("Longest common prefix: %s\n", str1 + lcp);

    return 0;
}