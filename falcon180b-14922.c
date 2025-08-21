//Falcon-180B DATASET v1.0 Category: Text processing ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_COUNT 1000
#define MAX_WORD_LENGTH 100

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    struct word_count word_counts[MAX_WORD_COUNT];
    int num_words = 0;
    int i;

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file\n");
        exit(1);
    }

    // Read each line of the input file
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        // Convert line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize line into words
        char *token = strtok(line, " \t\n\r\f");
        while (token!= NULL) {
            // Check if we have reached the maximum number of words
            if (num_words >= MAX_WORD_COUNT) {
                printf("Error: too many words in input file\n");
                exit(1);
            }

            // Add word to word_counts array
            strcpy(word_counts[num_words].word, token);
            word_counts[num_words].count = 1;
            num_words++;

            // Get next word
            token = strtok(NULL, " \t\n\r\f");
        }
    }

    // Print word counts
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    // Close input file
    fclose(input_file);

    return 0;
}