//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word {
    char *text;
    int count;
};

struct sentiment {
    int positive;
    int negative;
    int neutral;
};

void load_words(struct word words[], int num_words) {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: could not open words.txt\n");
        exit(1);
    }

    int i = 0;
    char line[100];
    while (fgets(line, 100, file)!= NULL && i < num_words) {
        struct word *word = &words[i];
        char *token = strtok(line, " ");
        strcpy(word->text, token);
        word->count = 1;
        i++;
    }

    fclose(file);
}

void analyze_sentiment(struct sentiment *sentiment, struct word words[], int num_words, char *text) {
    sentiment->positive = 0;
    sentiment->negative = 0;
    sentiment->neutral = 0;

    char *token = strtok(text, " ");
    while (token!= NULL) {
        bool found = false;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].text) == 0) {
                if (words[i].count == 1) {
                    sentiment->positive++;
                } else if (words[i].count == -1) {
                    sentiment->negative++;
                } else {
                    sentiment->neutral++;
                }
                found = true;
                break;
            }
        }
        if (!found) {
            sentiment->neutral++;
        }
        token = strtok(NULL, " ");
    }
}

int main() {
    struct word words[MAX_WORDS];
    int num_words = 0;

    load_words(words, num_words);

    char input[MAX_WORD_LENGTH];
    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        char *text = strtok(input, "\n");
        struct sentiment sentiment;
        analyze_sentiment(&sentiment, words, num_words, text);
        printf("Positive: %d\n", sentiment.positive);
        printf("Negative: %d\n", sentiment.negative);
        printf("Neutral: %d\n", sentiment.neutral);
    }

    return 0;
}