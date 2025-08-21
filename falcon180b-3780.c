//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
    int sentiment;
} WordFrequency;

void read_file(FILE *fp, char *filename, WordFrequency *words) {
    char line[1024];
    char *token;
    int i = 0;

    while (fgets(line, 1024, fp)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: maximum number of words exceeded.\n");
                exit(1);
            }
            strcpy(words[i].word, token);
            words[i].frequency = 1;
            words[i].sentiment = 0;
            i++;
            token = strtok(NULL, ",.?!;:");
        }
    }
}

void calculate_sentiment(WordFrequency *words) {
    int i;
    double sum_sentiment = 0;

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency > 0) {
            sum_sentiment += words[i].sentiment * words[i].frequency;
        }
    }

    printf("Sentiment score: %.2f\n", sum_sentiment / (double)MAX_WORDS);
}

int main(int argc, char *argv[]) {
    WordFrequency words[MAX_WORDS];
    FILE *fp;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    read_file(fp, argv[1], words);
    fclose(fp);

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency > 0) {
            printf("%s: %d (sentiment: %d)\n", words[i].word, words[i].frequency, words[i].sentiment);
        }
    }

    calculate_sentiment(words);

    return 0;
}