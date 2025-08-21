//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_counts(WordCount counts[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        counts[i].count = 0;
        strcpy(counts[i].word, "");
    }
}

int compare_words(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

void add_word(WordCount counts[], char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(counts[i].word, word) == 0) {
            counts[i].count++;
            return;
        }
    }
    strcpy(counts[0].word, word);
    counts[0].count = 1;
    qsort(counts, MAX_WORDS, sizeof(WordCount), compare_words);
}

void print_word_counts(WordCount counts[]) {
    int i;
    for (i = 0; i < MAX_WORDS && counts[i].word[0]!= '\0'; i++) {
        printf("%s: %d\n", counts[i].word, counts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount counts[MAX_WORDS];

    initialize_word_counts(counts);

    file = fopen("text_file.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i = 0;
        while ((word[i] = tolower(line[i]))!= '\0') {
            i++;
        }
        add_word(counts, word);
    }

    fclose(file);

    print_word_counts(counts);

    return 0;
}