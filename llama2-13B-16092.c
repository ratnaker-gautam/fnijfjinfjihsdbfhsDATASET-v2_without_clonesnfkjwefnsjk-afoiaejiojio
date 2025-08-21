//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_COUNT 1000

// Function to count the number of words in a given string
int count_words(char *str) {
    int word_count = 0;
    char *token = strtok(str, " ");

    while (token != NULL) {
        word_count++;
        token = strtok(NULL, " ");
    }

    return word_count;
}

int main() {
    // Ask the user for a string to count the words in
    printf("Enter a string to count the words: ");
    char str[100];
    fgets(str, 100, stdin);

    // Count the number of words in the string
    int word_count = count_words(str);

    // Print the result
    printf("There are %d words in the string.\n", word_count);

    // Ask the user if they want to count more strings
    printf("Do you want to count more strings? (y/n): ");
    char response[10];
    fgets(response, 10, stdin);

    // If the user responds "y", continue counting strings
    if (strcmp(response, "y") == 0) {
        // Ask the user for another string to count
        printf("Enter another string to count: ");
        char next_str[100];
        fgets(next_str, 100, stdin);

        // Count the number of words in the next string
        word_count = count_words(next_str);

        // Print the result
        printf("There are %d words in the next string.\n", word_count);
    }

    return 0;
}