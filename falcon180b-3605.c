//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define POSITIVE 1
#define NEGATIVE -1
#define NEUTRAL 0

typedef struct {
    char word[MAX_WORD_LENGTH];
    int sentiment;
} Word;

Word words[MAX_WORDS] = {{"happy", POSITIVE}, {"sad", NEGATIVE}, {"angry", NEGATIVE}, {"love", POSITIVE}, {"hate", NEGATIVE}, {"good", POSITIVE}, {"bad", NEGATIVE}, {"great", POSITIVE}, {"awful", NEGATIVE}, {"nice", POSITIVE}};
int num_words = 10;

int get_sentiment(char* sentence) {
    int sentiment = 0;
    int num_pos = 0;
    int num_neg = 0;
    int i;

    for (i = 0; i < strlen(sentence); i++) {
        if (isalpha(sentence[i])) {
            int j;
            for (j = 0; j < num_words; j++) {
                if (strcmp(sentence + i, words[j].word) == 0) {
                    if (words[j].sentiment == POSITIVE) {
                        num_pos++;
                    } else if (words[j].sentiment == NEGATIVE) {
                        num_neg++;
                    }
                    break;
                }
            }
        }
    }

    if (num_pos > num_neg) {
        sentiment = POSITIVE;
    } else if (num_pos < num_neg) {
        sentiment = NEGATIVE;
    } else {
        sentiment = NEUTRAL;
    }

    return sentiment;
}

int main() {
    char sentence[1000];

    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);

    int sentiment = get_sentiment(sentence);

    if (sentiment == POSITIVE) {
        printf("The sentence has a positive sentiment.\n");
    } else if (sentiment == NEGATIVE) {
        printf("The sentence has a negative sentiment.\n");
    } else {
        printf("The sentence has a neutral sentiment.\n");
    }

    return 0;
}