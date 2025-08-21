//Falcon-180B DATASET v1.0 Category: Educational ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *input_file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read input file
    while (fgets(line, sizeof(line), input_file)!= NULL) {
        // Convert line to lowercase
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                line[i] = tolower(line[i]);
            }
        }

        // Tokenize line into words
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Skip common words
            if (strlen(token) < 3) {
                token = strtok(NULL, ",.?!;:");
                continue;
            }

            // Check if word is already in array
            int found = 0;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, token) == 0) {
                    word_counts[i].count++;
                    found = 1;
                    break;
                }
            }

            // Add new word to array
            if (!found) {
                strcpy(word_counts[num_words].word, token);
                word_counts[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    // Print word counts
    printf("Word Counts:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    // Close input file
    fclose(input_file);

    return 0;
}