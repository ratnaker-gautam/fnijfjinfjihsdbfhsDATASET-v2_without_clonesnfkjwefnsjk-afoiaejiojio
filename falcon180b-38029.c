//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char word[MAX_WORD_LENGTH];
    char line[MAX_WORD_LENGTH];
    char *filename = argv[1];
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;

    // Read in the entire file
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Convert all characters to lowercase
        for (int i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Remove punctuation
        char *punctuation = ".,?!;:\"'()[]{}<>/\\-+=_*^%$@#&";
        char *p = strtok(line, punctuation);
        while (p!= NULL) {
            // Check if the word is already in the word count array
            int found = 0;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, p) == 0) {
                    word_counts[i].count++;
                    found = 1;
                    break;
                }
            }
            // If the word is not found, add it to the array
            if (!found) {
                if (num_words == MAX_WORDS) {
                    printf("Error: too many words in file.\n");
                    return 1;
                }
                strcpy(word_counts[num_words].word, p);
                word_counts[num_words].count = 1;
                num_words++;
            }
            p = strtok(NULL, punctuation);
        }
    }

    // Print the word count
    printf("Word count for %s:\n", filename);
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}