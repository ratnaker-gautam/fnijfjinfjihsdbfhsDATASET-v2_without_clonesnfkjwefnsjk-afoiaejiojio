//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 100

// Function to count the number of words in a line
int count_words(char *line) {
    int word_count = 0;
    char *token;

    while ((token = strtok(line, " ")) != NULL) {
        word_count++;
    }

    return word_count;
}

// Function to generate a random word from a dictionary
char *get_random_word() {
    char *word = NULL;
    int index = rand() % 100;

    switch (index) {
        case 0:
            word = "cat";
            break;
        case 1:
            word = "dog";
            break;
        case 2:
            word = "house";
            break;
        default:
            word = "apple";
            break;
    }

    return word;
}

int main() {
    char line[MAX_LINE_LENGTH];
    char *words[MAX_WORDS];
    int i;

    // Read a line from the user
    printf("Enter a line of text: ");
    fgets(line, MAX_LINE_LENGTH, stdin);

    // Tokenize the line into words
    char *token = strtok(line, " ");
    int word_count = count_words(line);

    // Allocate memory for the words
    for (i = 0; i < word_count; i++) {
        words[i] = malloc(strlen(token) + 1);
        strcpy(words[i], token);
        token = strtok(NULL, " ");
    }

    // Generate a random word from a dictionary
    char *random_word = get_random_word();

    // Print the line with the random word inserted
    printf("The line with the random word inserted is: %s %s\n", line, random_word);

    // Free the memory allocated for the words
    for (i = 0; i < word_count; i++) {
        free(words[i]);
    }

    return 0;
}