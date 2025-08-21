//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH + 1];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void readWords(struct WordFrequency *words, int *numWords) {
    FILE *file = fopen("words.txt", "r");
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    int i = 0;

    while ((read = getline(&line, &len, file))!= -1 && i < MAX_WORDS) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            struct WordFrequency *w = &words[i];
            strncpy(w->word, word, MAX_WORD_LENGTH);
            w->word[MAX_WORD_LENGTH] = '\0';
            w->frequency = 1;
            i++;
            word = strtok(NULL, ",.!?;:");
        }
    }

    qsort(words, i, sizeof(struct WordFrequency), compareWords);

    *numWords = i;

    fclose(file);
}

void countWords(struct WordFrequency *words, int numWords, FILE *output) {
    for (int i = 0; i < numWords; i++) {
        fprintf(output, "%s %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    struct WordFrequency words[MAX_WORDS];
    int numWords;

    readWords(words, &numWords);

    FILE *output = fopen("word_frequency.txt", "w");

    countWords(words, numWords, output);

    fclose(output);

    return 0;
}