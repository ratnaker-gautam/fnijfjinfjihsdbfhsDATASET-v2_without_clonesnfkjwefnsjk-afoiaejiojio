//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 20

// Function to count the number of words in a given string
int count_words(char *str) {
    int words = 0;
    char *token;

    while ((token = strtok(str, " ")) != NULL) {
        words++;
    }

    return words;
}

// Function to print a random word from a given string
void print_random_word(char *str) {
    int word_index = rand() % count_words(str);
    printf("%s\n", str[word_index]);
}

int main() {
    char *text = "This is a sample text for demonstrating the program.";
    char *new_text = malloc(strlen(text) * 2);

    // Tokenize the text into individual words
    char *token = strtok(text, " ");
    int words = 0;
    while (token != NULL) {
        new_text[words * 2] = token[0];
        new_text[words * 2 + 1] = token[1];
        words++;
        token = strtok(NULL, " ");
    }

    // Print a random word from the new text
    print_random_word(new_text);

    // Print the original text
    printf("Original text: %s\n", text);

    // Print the new text
    printf("New text: %s\n", new_text);

    free(new_text);

    return 0;
}