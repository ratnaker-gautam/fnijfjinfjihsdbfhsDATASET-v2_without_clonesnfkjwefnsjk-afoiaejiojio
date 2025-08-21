//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: search <filename> <word>\n");
        return 1;
    }

    char *filename = argv[1];
    char *word = argv[2];

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file '%s'\n", filename);
        return 1;
    }

    WordCount *word_counts = NULL;
    int num_words = 0;
    char line[MAX_LINE_LENGTH];

    // Read file and count words
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *token = strtok(line, " \t\n\r");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                // New word found
                WordCount *new_word_counts = realloc(word_counts, sizeof(WordCount) * (num_words + 1));
                if (new_word_counts == NULL) {
                    fprintf(stderr, "Error allocating memory\n");
                    return 1;
                }
                word_counts = new_word_counts;
                strcpy(word_counts[num_words].word, token);
                word_counts[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " \t\n\r");
        }
    }

    fclose(file);

    // Print results
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    free(word_counts);
    return 0;
}