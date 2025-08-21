//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024

// Function prototypes
void print_banner();
int count_words(const char *line);
bool is_space(char c);

int main() {
    print_banner();  // Display the artistic banner

    char line[MAX_LINE_LENGTH];
    int total_words = 0;

    printf("Enter text (Ctrl+D to end input):\n");
    
    // Read lines until EOF
    while (fgets(line, sizeof(line), stdin)) {
        total_words += count_words(line);
    }

    // Output the total word count
    printf("\n🎵 Total Word Count: %d 🎵\n", total_words);
    
    return 0;
}

// Function to print an artistic banner
void print_banner() {
    printf("**************************************************\n");
    printf(" *  Welcome to the C Word Count Tool!          *\n");
    printf(" *                                                *\n");
    printf(" *    Count your words, let creativity flow!    *\n");
    printf(" *                                                *\n");
    printf(" *            ~ A journey in words ~            *\n");
    printf("**************************************************\n\n");
}

// Function to count words in a line
int count_words(const char *line) {
    int count = 0;
    bool in_word = false;

    for (; *line; line++) {
        if (is_space(*line)) {
            if (in_word) {
                count++;
                in_word = false;
            }
        } else {
            in_word = true;  // We're in a word!
        }
    }

    // If line ends with a word
    if (in_word) {
        count++;
    }

    return count;
}

// Function to check if the character is whitespace
bool is_space(char c) {
    return c == ' ' || c == '\t' || c == '\n';
}