//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_COUNT 32

// Structure to store a line of text and its word count
typedef struct {
    char *line;
    int word_count;
} line_info;

// Function to count the number of words in a line
int word_count(char *line) {
    int i = 0;
    while (line[i] != '\0') {
        if (line[i] == ' ' || line[i] == '\t') {
            i++;
        }
    }
    return i;
}

// Function to print the first word of each line in uppercase
void print_first_word(char *line) {
    int i = 0;
    while (line[i] != '\0') {
        if (line[i] == ' ' || line[i] == '\t') {
            i++;
        }
        if (line[i] == '\0') {
            break;
        }
        line[i] = toupper(line[i]);
    }
}

// Function to print the last word of each line in lowercase
void print_last_word(char *line) {
    int i = 0;
    while (line[i] != '\0') {
        if (line[i] == ' ' || line[i] == '\t') {
            i++;
        }
        if (line[i] == '\0') {
            break;
        }
        line[i] = tolower(line[i]);
    }
}

int main() {
    // Initialize a line buffer and word count array
    char line_buffer[MAX_LINE_LENGTH];
    int word_count_array[MAX_WORD_COUNT];
    int i = 0;

    // Read lines from standard input and store them in the line buffer
    printf("Enter a line of text: ");
    fgets(line_buffer, MAX_LINE_LENGTH, stdin);

    // Count the number of words in the line and store it in the word count array
    word_count(line_buffer);

    // Print the first word of each line in uppercase
    for (i = 0; i < MAX_WORD_COUNT; i++) {
        print_first_word(line_buffer + i * 2);
    }

    // Print the last word of each line in lowercase
    for (i = 0; i < MAX_WORD_COUNT; i++) {
        print_last_word(line_buffer + i * 2);
    }

    return 0;
}