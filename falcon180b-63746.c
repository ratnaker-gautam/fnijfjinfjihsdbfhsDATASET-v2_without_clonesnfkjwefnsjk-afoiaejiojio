//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50
#define POSITIVE 1
#define NEGATIVE -1
#define NEUTRAL 0

typedef struct {
    char *word;
    int sentiment;
} Word;

int compare(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void read_words(FILE *fp, Word *words) {
    char line[100];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LEN) {
                len = MAX_WORD_LEN;
            }
            strncpy(words->word, word, len);
            words->sentiment = NEUTRAL;
            words++;
            word = strtok(NULL, ",.!?;:");
        }
    }
}

void free_words(Word *words) {
    free(words);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <sentiment_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: cannot open file %s\n", argv[1]);
        return 1;
    }

    Word *words = malloc(sizeof(Word) * MAX_WORDS);
    read_words(fp, words);
    fclose(fp);

    qsort(words, MAX_WORDS, sizeof(Word), compare);

    int total_sentiment = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "") == 0) {
            break;
        }
        total_sentiment += words[i].sentiment;
    }

    printf("Total sentiment: %d\n", total_sentiment);

    free_words(words);

    return 0;
}