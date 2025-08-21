//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LEN 1024

// Function to generate a random string
void generate_random_string(char *str) {
    int i, j;
    for (i = 0; i < MAX_LEN; i++) {
        str[i] = 'a' + (rand() % 26);
    }
    str[i] = '\0';
}

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    for (i = 0; i < MAX_LEN / 2; i++) {
        char temp = str[i];
        str[i] = str[MAX_LEN - i - 1];
        str[MAX_LEN - i - 1] = temp;
    }
}

int main() {
    char str[MAX_LEN];
    generate_random_string(str);
    printf("Original string: %s\n", str);

    // Reverse the string
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    // Append a suffix to the string
    char *suffix = " (Hello, World!)";
    strcat(str, suffix);
    printf("String with suffix: %s\n", str);

    // Remove the suffix from the string
    char *new_str = strrchr(str, ')');
    if (new_str != NULL) {
        *new_str = '\0';
    }
    printf("String without suffix: %s\n", str);

    // Replace all occurrences of a word in the string
    char *word_to_replace = "world";
    char *replacement = "universe";
    replace_word(str, word_to_replace, replacement);
    printf("String with replaced word: %s\n", str);

    return 0;
}

// Function to replace a word in a string
void replace_word(char *str, char *word_to_replace, char *replacement) {
    int i, j;
    for (i = 0; i < MAX_LEN; i++) {
        if (strcmp(str + i, word_to_replace) == 0) {
            strcpy(str + i, replacement);
        }
    }
}