//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MAX_LINES 100

// Generate a random word to display at the top of the output
void generate_random_word() {
    char word[MAX_WORD_LENGTH];
    srand(time(NULL));
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        word[i] = 'a' + (rand() % 26);
    }
    printf("Here's a random word to start: %s\n", word);
}

// Count the number of words in a line
int count_words(char *line) {
    int word_count = 0;
    char *token;

    // Tokenize the line into words
    while ((token = strtok(line, " ")) != NULL) {
        // Increment the word count
        word_count++;
    }

    return word_count;
}

// Count the number of lines in a file
int count_lines(char *filename) {
    int line_count = 0;
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        perror("Failed to open file");
        return 0;
    }

    char line[100];
    while (fgets(line, 100, file)) {
        line_count++;
    }

    fclose(file);
    return line_count;
}

int main() {
    srand(time(NULL));

    // Prompt the user to enter a file name
    char filename[100];
    printf("Enter a file name: ");
    fgets(filename, 100, stdin);

    // Count the number of words and lines in the file
    int word_count = 0;
    int line_count = 0;

    // Open the file and count the words and lines
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open file");
        return 1;
    }

    char line[100];
    while (fgets(line, 100, file)) {
        line_count++;
        word_count += count_words(line);
    }

    fclose(file);

    // Display the results
    printf("File: %s\n", filename);
    printf("Lines: %d\n", line_count);
    printf("Words: %d\n", word_count);

    return 0;
}