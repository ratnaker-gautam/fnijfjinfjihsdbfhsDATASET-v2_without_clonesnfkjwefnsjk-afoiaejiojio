//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 1024
#define MIN_WORD_LENGTH 3

// Function to print the processed text
void print_text(char *text) {
    printf("%s\n", text);
}

// Function to count the number of words in the text
int count_words(char *text) {
    int word_count = 0;
    char *token = strtok(text, " ");
    while (token != NULL) {
        word_count++;
        token = strtok(NULL, " ");
    }
    return word_count;
}

// Function to print the longest word in the text
void print_longest_word(char *text) {
    char *word = NULL;
    int longest_word_length = 0;
    char *token = strtok(text, " ");
    while (token != NULL) {
        int word_length = strcspn(token, " ");
        if (word_length > longest_word_length) {
            longest_word_length = word_length;
            word = token;
        }
        token = strtok(NULL, " ");
    }
    if (word != NULL) {
        printf("Longest word: %s (%d characters)\n", word, longest_word_length);
    }
}

int main() {
    char text[MAX_LINE_LENGTH];
    printf("Enter a sentence or paragraph: ");
    fgets(text, MAX_LINE_LENGTH, stdin);

    // Count the number of words in the text
    int word_count = count_words(text);
    printf("Number of words: %d\n", word_count);

    // Print the longest word in the text
    print_longest_word(text);

    // Print the text with each word on a new line
    char *token = strtok(text, " ");
    while (token != NULL) {
        printf("%s\n", token);
        token = strtok(NULL, " ");
    }

    return 0;
}