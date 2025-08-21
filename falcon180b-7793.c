//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define MAX_LINE_LEN 500
#define MAX_WORD_COUNT 10000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compare_wordcounts(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    int word_count = 0;
    WordCount *word_counts = NULL;
    int i;

    // Open input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read words from input file
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            int len = strlen(token);
            if (len > MAX_WORD_LEN) {
                len = MAX_WORD_LEN;
            }
            strncpy(word, token, len);
            word[len] = '\0';
            word_count++;

            // Allocate memory for word count array if necessary
            if (word_count == MAX_WORD_COUNT) {
                WordCount *new_word_counts = realloc(word_counts, sizeof(WordCount) * (word_count + 1));
                if (new_word_counts == NULL) {
                    printf("Error allocating memory for word counts.\n");
                    exit(1);
                }
                word_counts = new_word_counts;
            }

            // Add word to word count array
            WordCount *wc = &word_counts[word_count - 1];
            strcpy(wc->word, word);
            wc->count = 1;

            token = strtok(NULL, ",.!?;:");
        }
    }

    // Close input file
    fclose(fp);

    // Sort word counts alphabetically
    qsort(word_counts, word_count, sizeof(WordCount), compare_wordcounts);

    // Print word counts
    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    // Free memory
    free(word_counts);

    return 0;
}