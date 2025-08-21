//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int word_compare(const void *a, const void *b) {
    WordFrequency *word_a = (WordFrequency *) a;
    WordFrequency *word_b = (WordFrequency *) b;
    return strcmp(word_a->word, word_b->word);
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH + 1];
    WordFrequency words[MAX_WORDS];
    int num_words = 0;

    // Open input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    // Read in words
    while (fgets(line, MAX_WORD_LENGTH + 1, file)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            if (num_words < MAX_WORDS) {
                strcpy(words[num_words].word, word);
                words[num_words].frequency = 1;
                num_words++;
            } else {
                printf("Error: too many unique words.\n");
                exit(1);
            }
            word = strtok(NULL, " ");
        }
    }

    // Sort words alphabetically
    qsort(words, num_words, sizeof(WordFrequency), word_compare);

    // Print word frequencies
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    // Close input file
    fclose(file);

    return 0;
}