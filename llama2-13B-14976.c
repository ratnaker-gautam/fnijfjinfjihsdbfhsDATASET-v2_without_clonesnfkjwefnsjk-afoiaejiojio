//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(str); i++) {
        temp = str[i];
        str[i] = str[strlen(str) - i - 1];
        str[strlen(str) - i - 1] = temp;
    }
}

// Function to remove duplicates from a string
void remove_duplicates(char *str) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(str); i++) {
        temp = str[i];
        for (j = i + 1; j < strlen(str); j++) {
            if (str[j] == temp) {
                str[j] = '\0';
            }
        }
    }
}

// Function to find the longest common prefix of two strings
void find_lcp(char *str1, char *str2) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(str1) && i < strlen(str2); i++) {
        temp = str1[i];
        if (str2[i] != temp) {
            break;
        }
    }
    for (; i < strlen(str1) && i < strlen(str2); i++) {
        str1[i] = '\0';
    }
}

int main() {
    char str1[] = "hello world";
    char str2[] = "world hello";

    // Reverse the first string
    reverse_string(str1);

    // Remove duplicates from the second string
    remove_duplicates(str2);

    // Find the longest common prefix of the two strings
    find_lcp(str1, str2);

    printf("First string: %s\n", str1);
    printf("Second string: %s\n", str2);
    printf("Longest common prefix: %s\n", str1);

    return 0;
}