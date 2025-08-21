//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *input_file;
    char line[MAX_WORD_LENGTH];
    struct word_count words[MAX_WORDS];
    int num_words = 0;
    int i, j;

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Initialize all word counts to zero
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    // Read input file line by line
    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        // Convert line to lowercase
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize line into words
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Check if word is already in array
            for (j = 0; j < num_words; j++) {
                if (strcmp(token, words[j].word) == 0) {
                    // Word already exists, increment count
                    words[j].count++;
                    break;
                }
            }
            // Word does not exist, add to array
            if (j == num_words) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
                if (num_words == MAX_WORDS) {
                    printf("Reached maximum number of words.\n");
                    exit(1);
                }
            }
            // Get next token
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Close input file
    fclose(input_file);

    // Print word counts
    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}