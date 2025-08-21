//Falcon-180B DATASET v1.0 Category: Text processing ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int count;
} WordCount;

int main() {
    char input[MAX_LINE_LENGTH];
    char *line;
    WordCount *word_counts;
    int num_words;
    int i;

    // Allocate memory for word counts
    word_counts = malloc(MAX_WORD_LENGTH * sizeof(WordCount));
    if (word_counts == NULL) {
        fprintf(stderr, "Error: could not allocate memory for word counts.\n");
        return 1;
    }

    // Initialize all word counts to zero
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        word_counts[i].word = NULL;
        word_counts[i].count = 0;
    }

    // Read input file
    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: could not open input file.\n");
        return 1;
    }

    // Process each line of input
    while (fgets(input, MAX_LINE_LENGTH, input_file)!= NULL) {
        // Convert line to lowercase
        for (i = 0; input[i]!= '\0'; i++) {
            input[i] = tolower(input[i]);
        }

        // Count words in line
        line = strtok(input, " \t\n\r\f\v");
        num_words = 0;
        while (line!= NULL) {
            if (num_words >= MAX_WORD_LENGTH) {
                fprintf(stderr, "Error: maximum number of words exceeded.\n");
                return 1;
            }

            if (strlen(line) >= MAX_WORD_LENGTH) {
                fprintf(stderr, "Error: word is too long.\n");
                return 1;
            }

            if (word_counts[num_words].word == NULL) {
                word_counts[num_words].word = malloc(MAX_WORD_LENGTH * sizeof(char));
                if (word_counts[num_words].word == NULL) {
                    fprintf(stderr, "Error: could not allocate memory for word.\n");
                    return 1;
                }
            }

            strcpy(word_counts[num_words].word, line);
            word_counts[num_words].count++;

            line = strtok(NULL, " \t\n\r\f\v");
            num_words++;
        }
    }

    // Print word counts
    fprintf(stdout, "Word\tCount\n");
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        if (word_counts[i].word!= NULL) {
            fprintf(stdout, "%s\t%d\n", word_counts[i].word, word_counts[i].count);
        }
    }

    // Free memory
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        if (word_counts[i].word!= NULL) {
            free(word_counts[i].word);
        }
    }
    free(word_counts);

    return 0;
}