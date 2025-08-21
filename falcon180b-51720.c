//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char *sentiment;
    int value;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {{"positive", 1}, {"negative", -1}, {"neutral", 0}};

void process_word(char *word) {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(word, sentiments[i].sentiment) == 0) {
            return;
        }
    }
    printf("Unknown sentiment: %s\n", word);
    exit(1);
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i, j, k;
    WordCount word_counts[26];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    i = 0;
    while (sentence[i]!= '\0') {
        if (isalpha(sentence[i])) {
            j = 0;
            while (isalpha(sentence[i]) && j < MAX_WORD_LENGTH - 1) {
                word[j++] = tolower(sentence[i++]);
            }
            word[j] = '\0';
            process_word(word);
        } else {
            i++;
        }
    }

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        printf("%s: %d\n", sentiments[i].sentiment, sentiments[i].value);
    }

    return 0;
}