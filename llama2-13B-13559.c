//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STRING_LENGTH 1024

// Function to reverse a string
void reverse_string(char *str) {
    int i, j, temp;

    for (i = 0; i < strlen(str); i++) {
        j = strlen(str) - i - 1;
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to rotate a string by n positions
void rotate_string(char *str, int n) {
    int i, j, temp;

    for (i = 0; i < n; i++) {
        j = i + (strlen(str) - 1);
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to find the longest common prefix of two strings
char *find_longest_common_prefix(char *str1, char *str2) {
    int i, j;

    for (i = 0; i < strlen(str1) && i < strlen(str2); i++) {
        if (str1[i] != str2[i]) break;
    }

    return str1 + i;
}

int main() {
    char str1[] = "hello";
    char str2[] = "level";
    char *longest_common_prefix = find_longest_common_prefix(str1, str2);

    printf("Longest common prefix: %s\n", longest_common_prefix);

    // Reverse the strings and print them
    reverse_string(str1);
    reverse_string(str2);

    printf("Reversed strings: %s %s\n", str1, str2);

    // Rotate the strings by 2 positions
    rotate_string(str1, 2);
    rotate_string(str2, 2);

    printf("Rotated strings: %s %s\n", str1, str2);

    return 0;
}