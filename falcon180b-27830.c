//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word_count *wc1 = a;
    const struct word_count *wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

void print_word_counts(struct word_count *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%-20s %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char line[100];
    char *token;
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;

    file = fopen("romeo_and_juliet.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.!?;:\"'");

        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }

            strcpy(word_counts[num_words].word, token);
            word_counts[num_words].count++;
            num_words++;

            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    print_word_counts(word_counts, num_words);

    return 0;
}