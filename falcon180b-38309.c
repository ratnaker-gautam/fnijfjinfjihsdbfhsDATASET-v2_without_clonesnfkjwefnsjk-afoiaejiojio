//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Define the maximum number of words in a line
#define MAX_WORDS_PER_LINE 100

// Define the maximum length of a word
#define MAX_WORD_LENGTH 50

// Define the maximum number of lines in the ebook
#define MAX_LINES 1000

// Define the maximum length of an ebook line
#define MAX_LINE_LENGTH 200

// Define the structure of an ebook line
typedef struct {
    char words[MAX_WORDS_PER_LINE][MAX_WORD_LENGTH];
    int num_words;
} EbookLine;

// Define the structure of an ebook
typedef struct {
    EbookLine lines[MAX_LINES];
    int num_lines;
} Ebook;

// Function to initialize an ebook
void init_ebook(Ebook* ebook) {
    ebook->num_lines = 0;
}

// Function to add a line to the ebook
void add_line(Ebook* ebook, const char* text) {
    EbookLine line;
    int i, j, k, word_count = 0;

    // Initialize the line
    line.num_words = 0;

    // Parse the line and count the number of words
    for (i = 0; i < strlen(text); i++) {
        if (isspace(text[i])) {
            continue;
        }
        for (j = i; j < strlen(text) &&!isspace(text[j]); j++) {
            if (word_count >= MAX_WORDS_PER_LINE) {
                break;
            }
            line.words[word_count][k = 0] = tolower(text[j]);
            while (j < strlen(text) &&!isspace(text[j])) {
                k++;
                if (k >= MAX_WORD_LENGTH) {
                    break;
                }
                line.words[word_count][k] = tolower(text[j]);
                j++;
            }
            word_count++;
        }
    }

    // Add the line to the ebook
    if (ebook->num_lines >= MAX_LINES) {
        return;
    }
    ebook->lines[ebook->num_lines++] = line;
}

// Function to print an ebook line
void print_line(const EbookLine* line) {
    int i, j;

    for (i = 0; i < line->num_words; i++) {
        for (j = 0; j < strlen(line->words[i]); j++) {
            printf("%c", line->words[i][j]);
        }
        printf(" ");
    }
    printf("\n");
}

// Function to print an ebook
void print_ebook(const Ebook* ebook) {
    int i;

    for (i = 0; i < ebook->num_lines; i++) {
        print_line(&ebook->lines[i]);
    }
}

// Main function
int main() {
    Ebook ebook;
    char input[MAX_LINE_LENGTH];
    char* token;

    // Initialize the ebook
    init_ebook(&ebook);

    // Read the ebook from standard input
    while (fgets(input, MAX_LINE_LENGTH, stdin)!= NULL) {
        add_line(&ebook, input);
    }

    // Print the ebook
    print_ebook(&ebook);

    return 0;
}