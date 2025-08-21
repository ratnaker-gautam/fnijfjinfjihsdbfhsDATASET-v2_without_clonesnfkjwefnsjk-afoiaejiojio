//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32

// Function to print a line of text with a specified color
void print_line(const char* line, int color) {
    if (color == 1) {
        printf("\033[31m%s\033[0m", line);
    } else if (color == 2) {
        printf("\033[32m%s\033[0m", line);
    } else {
        printf("%s", line);
    }
}

// Function to count the number of words in a line of text
int count_words(const char* line) {
    int word_count = 0;
    char* token = strtok(line, " ");
    while (token != NULL) {
        word_count++;
        token = strtok(NULL, " ");
    }
    return word_count;
}

// Function to print a line of text with each word colored differently
void print_colored_line(const char* line) {
    int word_count = count_words(line);
    for (int i = 0; i < word_count; i++) {
        char* word = strtok(line, " ");
        if (i % 2 == 0) {
            print_line(word, 1); // Even-numbered words are red
        } else {
            print_line(word, 2); // Odd-numbered words are green
        }
    }
}

int main() {
    // Read a line of text from the user
    char line[MAX_LINE_LENGTH];
    printf("Enter a line of text: ");
    fgets(line, MAX_LINE_LENGTH, stdin);

    // Print the line of text with each word colored differently
    print_colored_line(line);

    return 0;
}