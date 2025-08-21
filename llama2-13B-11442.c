//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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

// Function to remove duplicate characters from a string
void remove_dupes(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = 0; i < strlen(str); i++) {
        if (str[i] != str[j]) {
            str[j] = str[i];
            j++;
        }
    }
    str[j] = '\0';
}

// Function to find and replace all occurrences of a substring in a string
void find_replace(char *str, char *find, char *replace) {
    int i, j;

    for (i = 0, j = 0; i < strlen(str); i++) {
        if (str[i] == find[0]) {
            j = 0;
            while (j < strlen(find) && str[i + j] == find[j]) {
                j++;
            }
            if (j > 0) {
                str[i + j] = replace[0];
            }
        }
    }
}

int main() {
    char str[50] = "The quick brown fox jumps over the lazy dog";
    char str2[50] = "The quick brown fox jumps over the lazy dog";

    // Example 1: Reverse a string
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    // Example 2: Remove duplicate characters from a string
    remove_dupes(str);
    printf("String without duplicates: %s\n", str);

    // Example 3: Find and replace all occurrences of a substring in a string
    find_replace(str, "fox", " rabbit");
    printf("Modified string: %s\n", str);

    // Example 4: Find and replace all occurrences of a substring in a string using a function
    find_replace(str2, "fox", "rabbit");
    printf("Modified string: %s\n", str2);

    return 0;
}