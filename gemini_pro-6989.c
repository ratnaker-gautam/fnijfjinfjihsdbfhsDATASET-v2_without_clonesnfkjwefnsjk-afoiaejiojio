//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to remove all non-alphabetic characters from a string
char *remove_non_alpha(char *str) {
    char *new_str = malloc(strlen(str) + 1);
    int i = 0, j = 0;
    while (str[i]) {
        if (isalpha(str[i])) {
            new_str[j++] = str[i];
        }
        i++;
    }
    new_str[j] = '\0';
    return new_str;
}

// Function to count the number of words in a string
int count_words(char *str) {
    int count = 0;
    int i = 0;
    while (str[i]) {
        if (str[i] == ' ' && str[i + 1] != ' ') {
            count++;
        }
        i++;
    }
    return count;
}

// Function to find the longest word in a string
char *find_longest_word(char *str) {
    char *longest_word = "";
    int max_length = 0;
    char *word = strtok(str, " ");
    while (word) {
        int length = strlen(word);
        if (length > max_length) {
            max_length = length;
            longest_word = word;
        }
        word = strtok(NULL, " ");
    }
    return longest_word;
}

// Function to reverse a string
char *reverse_string(char *str) {
    int length = strlen(str);
    char *new_str = malloc(length + 1);
    int i = 0;
    int j = length - 1;
    while (i < length) {
        new_str[i] = str[j];
        i++;
        j--;
    }
    new_str[length] = '\0';
    return new_str;
}

// Main function
int main() {
    char *str = "Hello, world! This is a test string.";

    // Remove all non-alphabetic characters from the string
    char *new_str = remove_non_alpha(str);
    printf("New string without non-alphabetic characters: %s\n", new_str);

    // Count the number of words in the string
    int count = count_words(str);
    printf("Number of words in the string: %d\n", count);

    // Find the longest word in the string
    char *longest_word = find_longest_word(str);
    printf("Longest word in the string: %s\n", longest_word);

    // Reverse the string
    char *reversed_str = reverse_string(str);
    printf("Reversed string: %s\n", reversed_str);

    // Free the allocated memory
    free(new_str);
    free(reversed_str);

    return 0;
}