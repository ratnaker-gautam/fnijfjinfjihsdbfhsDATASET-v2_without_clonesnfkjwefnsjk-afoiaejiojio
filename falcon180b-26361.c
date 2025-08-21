//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordCount;

int compare_wordcounts(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    char *words[MAX_WORDS];
    int num_words = 0;
    WordCount word_counts[MAX_WORDS];

    // Read in the file and count the frequency of each word
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, words[i]) == 0) {
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: Too many unique words.\n");
                    exit(1);
                }
                words[num_words] = strdup(word);
                word_counts[num_words].word = words[num_words];
                word_counts[num_words].count = 1;
                num_words++;
            } else {
                word_counts[i].count++;
            }
            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(fp);

    // Sort the word counts by frequency
    qsort(word_counts, num_words, sizeof(WordCount), compare_wordcounts);

    // Print the word counts
    printf("Word Counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}