//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compare(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *) a;
    WordFrequency *word2 = (WordFrequency *) b;

    if (word1->frequency > word2->frequency)
        return -1;
    else if (word1->frequency < word2->frequency)
        return 1;
    else
        return 0;
}

int main() {
    FILE *file;
    char word[MAX_WORD_LENGTH];
    char *line = NULL;
    size_t len = 0;
    int num_words = 0;
    WordFrequency words[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while ((getline(&line, &len, file))!= -1) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            num_words++;

            if (num_words >= MAX_WORDS) {
                printf("Reached maximum number of words.\n");
                exit(1);
            }

            strcpy(words[num_words].word, token);
            words[num_words].frequency = 1;

            token = strtok(NULL, ",.?!;:");
        }
    }

    qsort(words, num_words, sizeof(WordFrequency), compare);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    fclose(file);
    return 0;
}