//Falcon-180B DATASET v1.0 Category: Text processing ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000

// Function prototypes
void process_text(char *text);
void count_words(char *text);
void count_chars(char *text);
void count_lines(char *text);
void reverse_text(char *text);

int main() {
    char text[MAX_LINE_LENGTH];

    // Get input text from user
    printf("Enter some text:\n");
    fgets(text, MAX_LINE_LENGTH, stdin);

    // Remove trailing newline character
    text[strcspn(text, "\n")] = '\0';

    // Process text
    process_text(text);

    return 0;
}

void process_text(char *text) {
    printf("Original text:\n%s\n", text);
    count_words(text);
    count_chars(text);
    count_lines(text);
    reverse_text(text);
}

void count_words(char *text) {
    int word_count = 0;
    char *word = strtok(text, " ");

    while (word!= NULL) {
        word_count++;
        word = strtok(NULL, " ");
    }

    printf("Number of words: %d\n", word_count);
}

void count_chars(char *text) {
    int char_count = strlen(text);

    printf("Number of characters: %d\n", char_count);
}

void count_lines(char *text) {
    int line_count = 0;
    char *line = strtok(text, "\n");

    while (line!= NULL) {
        line_count++;
        line = strtok(NULL, "\n");
    }

    printf("Number of lines: %d\n", line_count);
}

void reverse_text(char *text) {
    int length = strlen(text);
    char reversed_text[length + 1];
    int i, j;

    for (i = length - 1, j = 0; i >= 0; i--, j++) {
        reversed_text[j] = text[i];
    }

    reversed_text[length] = '\0';

    printf("Reversed text:\n%s\n", reversed_text);
}