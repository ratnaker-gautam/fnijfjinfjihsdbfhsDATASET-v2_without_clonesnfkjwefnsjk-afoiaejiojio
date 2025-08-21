//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    if ((file = fopen("resume.txt", "r")) == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    // Initialize all word counts to 0
    for (i = 0; i < MAX_WORDS; i++) {
        word_counts[i].count = 0;
    }

    // Read file line by line
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Tokenize line into words
        word = strtok(line, " ");
        while (word!= NULL) {
            // Check if we've reached the maximum number of words
            if (num_words >= MAX_WORDS) {
                printf("Error: maximum number of words reached.\n");
                exit(1);
            }

            // Convert word to lowercase
            for (int j = 0; j < strlen(word); j++) {
                word[j] = tolower(word[j]);
            }

            // Count the frequency of the word
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }

            // Add the word to the word count array if it's not already there
            if (i == num_words) {
                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }

            word = strtok(NULL, " ");
        }
    }

    // Print the word counts
    printf("Word Counts:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}