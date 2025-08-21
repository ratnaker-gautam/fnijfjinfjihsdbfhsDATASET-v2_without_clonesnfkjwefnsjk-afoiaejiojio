//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to print an error message and exit the program
void die(const char* message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(EXIT_FAILURE);
}

// Function to read a line of input from the user
char* read_line() {
    char* line = malloc(MAX_LINE_LENGTH);
    if (line == NULL) {
        die("Failed to allocate memory for line");
    }

    printf("Enter a line of text: ");
    if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
        die("Failed to read line");
    }

    return line;
}

// Function to count the number of words in a line of text
int count_words(const char* line) {
    int count = 0;
    char* word = strtok(line, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to print the number of words in a line of text
void print_word_count(const char* line, int count) {
    printf("The line \"%s\" contains %d words.\n", line, count);
}

int main() {
    char* line = NULL;

    // Read a line of input from the user
    line = read_line();

    // Count the number of words in the line
    int count = count_words(line);

    // Print the word count
    print_word_count(line, count);

    // Free the memory allocated for the line
    free(line);

    return 0;
}