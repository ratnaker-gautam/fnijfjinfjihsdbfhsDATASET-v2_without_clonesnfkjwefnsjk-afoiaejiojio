//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

// Global variables
char *text = "The quick brown fox jumps over the lazy dog.";
int word_count = 0;
int line_count = 0;

// Function to count the number of words in a line
void count_words(char *line) {
    int i, j;
    for (i = 0; line[i] != '\0'; i++) {
        if (line[i] == ' ' || line[i] == '\t') {
            word_count++;
        }
    }
}

// Function to count the number of lines in a text
void count_lines(char *text) {
    int i = 0;
    while (text[i] != '\0') {
        if (text[i] == '\n') {
            line_count++;
        }
        i++;
    }
}

int main() {
    // Initialize the text and word count
    text = "The quick brown fox jumps over the lazy dog.";
    word_count = 0;
    line_count = 0;

    // Count the number of words in each line
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == '\n') {
            count_words(text + i);
            i++;
        }
    }

    // Print the word count and line count
    printf("Word count: %d\n", word_count);
    printf("Line count: %d\n", line_count);

    // Generate a random line from the text
    int random_line_index = rand() % strlen(text);
    char *random_line = text + random_line_index;

    // Print the random line
    printf("Random line: %s\n", random_line);

    // Generate a random word from the text
    int random_word_index = rand() % strlen(random_line);
    char *random_word = random_line + random_word_index;

    // Print the random word
    printf("Random word: %s\n", random_word);

    return 0;
}