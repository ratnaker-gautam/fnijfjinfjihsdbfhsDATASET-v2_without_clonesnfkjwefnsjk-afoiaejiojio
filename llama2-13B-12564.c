//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_WORDS 100

// Function to count the number of words in a line
int count_words(char *line) {
    int num_words = 0;
    char *token;

    while ((token = strtok(line, " \t")) != NULL) {
        num_words++;
    }

    return num_words;
}

// Function to print the number of words in each line
void print_word_count(char *line) {
    int num_words = count_words(line);
    printf("%s: %d\n", line, num_words);
}

// Function to process the text
void process_text(char *text) {
    char *line;
    int i = 0;

    // Tokenize the text into lines
    while ((line = strtok(text, "\n")) != NULL) {
        print_word_count(line);
        i++;
    }

    // Print the total number of words in the text
    printf("Total words: %d\n", i);
}

int main() {
    char text[MAX_LINE_LENGTH];

    // Read the text from the user
    printf("Enter the text to process: ");
    fgets(text, MAX_LINE_LENGTH, stdin);

    // Process the text
    process_text(text);

    return 0;
}