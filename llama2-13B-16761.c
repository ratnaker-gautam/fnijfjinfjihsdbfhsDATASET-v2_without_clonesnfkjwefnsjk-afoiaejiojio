//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: careful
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

// Function to generate a random word from a list of words
char *get_random_word(char *words[], int num_words) {
    int random_index = rand() % num_words;
    return words[random_index];
}

int main() {
    // Define a list of words
    char words[MAX_WORDS][50];
    int i;

    // Initialize the list of words
    for (i = 0; i < MAX_WORDS; i++) {
        words[i][0] = '\0';
    }

    // Read a line of text from the user
    char line[MAX_LINE_LENGTH];
    printf("Enter a line of text: ");
    fgets(line, MAX_LINE_LENGTH, stdin);

    // Count the number of words in the line
    int word_count = count_words(line);

    // Generate a random word from the list of words
    char *random_word = get_random_word(words, word_count);

    // Print the random word and the line of text with the word highlighted
    printf("The random word is: %s\n", random_word);
    printf("The line of text is: %s\n", line);

    // Highlight the random word in the line of text
    char *token = strtok(line, " ");
    int j = 0;

    while (token != NULL) {
        if (strcmp(token, random_word) == 0) {
            printf("%s", token);
            printf("**%s**\n", token);
            j++;
        } else {
            printf("%s", token);
        }

        token = strtok(NULL, " ");
    }

    printf("Highlighted line of text: %s\n", line);

    return 0;
}