//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 1024

void main() {
    char *str = "Hello, World!";
    char *new_str = "";

    // Example 1: Uppercase and reverse a string
    for (int i = 0; i < strlen(str); i++) {
        new_str[i] = toupper(str[i]);
    }
    new_str[strlen(str)] = '\0';
    printf("Original string: %s\n", str);
    printf("Reversed and uppercase string: %s\n", new_str);

    // Example 2: Replace all occurrences of a word
    char *word_to_replace = "World";
    char *replacement = "Universe";
    int count = 0;
    for (int i = 0; i < strlen(str); i++) {
        if (strcmp(str + i, word_to_replace) == 0) {
            strcpy(str + i, replacement);
            count++;
        }
    }
    printf("Original string: %s\n", str);
    printf("Replaced string with %s: %s\n", word_to_replace, str);

    // Example 3: Remove leading and trailing spaces
    char *new_str2 = "";
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] != ' ' && str[i] != '\0') {
            new_str2[i] = str[i];
        }
    }
    new_str2[strlen(str)] = '\0';
    printf("Original string: %s\n", str);
    printf("String without leading and trailing spaces: %s\n", new_str2);

    // Example 4: Find the first occurrence of a word
    char *word_to_find = "Hello";
    int index = 0;
    for (int i = 0; i < strlen(str); i++) {
        if (strcmp(str + i, word_to_find) == 0) {
            index = i;
            break;
        }
    }
    printf("Original string: %s\n", str);
    printf("First occurrence of %s: %d\n", word_to_find, index);

    // Example 5: Check if a string is a palindrome
    if (strcmp(str, str + strlen(str) - 1) == 0) {
        printf("String is a palindrome: %s\n", str);
    } else {
        printf("String is not a palindrome: %s\n", str);
    }

    return 0;
}