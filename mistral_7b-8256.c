//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define global variables
char text[1024];
int word_count = 0;
int line_count = 0;

// Function to count words in a given string
int count_words(char *str) {
    int count = 0;
    int in_word = 0;

    for (int i = 0; str[i]; i++) {
        if (isalpha(str[i])) {
            if (!in_word) {
                count++;
                in_word = 1;
            }
        } else {
            if (in_word) {
                in_word = 0;
            }
        }
    }

    if (in_word) count++; // count last word

    return count;
}

// Function to read lines from stdin
void read_line() {
    int c;

    line_count++;

    for (int i = 0; i < sizeof(text) - 1; i++) {
        c = getchar();

        if (c == EOF || c == '\n') {
            text[i] = '\0';
            break;
        }

        text[i] = c;
    }

    word_count += count_words(text);
}

int main() {
    // Welcome message
    printf("🚀 Welcome to the Word Count Galactic Explorer! 🌠\n");

    // Read lines from stdin until EOF
    while (fgetc(stdin) != EOF) read_line();

    // Output word count
    printf("🌠 You have used %d words across %d lines! 💬\n", word_count, line_count);

    return 0;
}