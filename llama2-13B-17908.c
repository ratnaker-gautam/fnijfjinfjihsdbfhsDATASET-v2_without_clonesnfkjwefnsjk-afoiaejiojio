//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 25
#define MAX_LINES 100

struct word {
    char *text;
    int count;
};

struct line {
    char *text;
    struct word *words;
};

int main() {
    struct line lines[MAX_LINES];
    int i, j, k;
    char line[100];

    // Initialize the line and word arrays
    for (i = 0; i < MAX_LINES; i++) {
        lines[i].text = malloc(100 * sizeof(char));
        lines[i].words = malloc(MAX_WORD_LENGTH * sizeof(struct word));
    }

    // Read the input text from the user
    printf("Enter a text to count words: ");
    fgets(line, 100, stdin);

    // Tokenize the input text into words
    for (i = 0; i < strlen(line); i++) {
        if (isspace(line[i])) {
            // Check if the current character is a space
            if (line[i] == ' ') {
                // If it is, then we found a word boundary
                j = i - 1;
                while (j >= 0 && !isspace(line[j])) {
                    // Backtrack to the previous non-space character
                    j--;
                }
                // Add the word to the line's word array
                lines[i].words[k] = (struct word) {
                    .text = &line[j + 1],
                    .count = 1
                };
                k++;
            }
        }
    }

    // Print the word count for each line
    for (i = 0; i < MAX_LINES; i++) {
        printf("Line %d:", i + 1);
        for (j = 0; j < k; j++) {
            printf(" %s (%d)", lines[i].words[j].text, lines[i].words[j].count);
        }
        printf("\n");
    }

    // Free the memory allocated for the line and word arrays
    for (i = 0; i < MAX_LINES; i++) {
        free(lines[i].text);
        for (j = 0; j < k; j++) {
            free(lines[i].words[j].text);
        }
        free(lines[i].words);
    }

    return 0;
}