//Falcon-180B DATASET v1.0 Category: Data mining ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

typedef struct {
    char *word;
    int count;
} WordCount;

int compare_counts(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *) a;
    WordCount *wc2 = (WordCount *) b;
    return (*wc2).count - (*wc1).count;
}

int compare_words(const void *a, const void *b) {
    char *str1 = (char *) a;
    char *str2 = (char *) b;
    return strcmp(str1, str2);
}

int main() {
    FILE *fp;
    char line[1000];
    char *word;
    int word_count = 0;
    int max_word_len = 0;
    WordCount *word_counts = NULL;
    int num_word_counts = 0;
    int i;

    // Open input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read input file
    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            // Convert word to lowercase
            for (i = 0; word[i]!= '\0'; i++) {
                word[i] = tolower(word[i]);
            }

            // Increment word count
            word_count++;

            // Check if word is longer than max_word_len
            int word_len = strlen(word);
            if (word_len > max_word_len) {
                max_word_len = word_len;
            }

            // Add word to word_counts array
            WordCount *wc = realloc(word_counts, sizeof(WordCount) * (num_word_counts + 1));
            if (wc == NULL) {
                printf("Error reallocating memory.\n");
                exit(1);
            }
            word_counts = wc;
            word_counts[num_word_counts].word = strdup(word);
            word_counts[num_word_counts].count = 1;
            num_word_counts++;

            // Move to next word
            word = strtok(NULL, ",.?!;:");
        }
    }

    // Close input file
    fclose(fp);

    // Sort word_counts array by count
    qsort(word_counts, num_word_counts, sizeof(WordCount), compare_counts);

    // Print word count
    printf("Word count: %d\n", word_count);

    // Print max word length
    printf("Max word length: %d\n", max_word_len);

    // Print word frequencies
    printf("Word frequencies:\n");
    for (i = 0; i < num_word_counts; i++) {
        printf("%-20s %d\n", word_counts[i].word, word_counts[i].count);
    }

    // Free memory
    for (i = 0; i < num_word_counts; i++) {
        free(word_counts[i].word);
    }
    free(word_counts);

    return 0;
}