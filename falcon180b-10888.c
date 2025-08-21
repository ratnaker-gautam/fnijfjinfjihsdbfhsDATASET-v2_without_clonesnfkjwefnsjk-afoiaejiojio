//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int sentiment;
} WordSentiment;

WordSentiment words[MAX_WORDS];
int numWords = 0;

void addWord(char *word, int sentiment) {
    if (numWords >= MAX_WORDS) {
        printf("Error: Too many words!\n");
        return;
    }
    WordSentiment *newWord = &words[numWords];
    newWord->word = malloc(strlen(word) + 1);
    strcpy(newWord->word, word);
    newWord->sentiment = sentiment;
    numWords++;
}

int getSentiment(char *text) {
    int sentiment = 0;
    int numPositiveWords = 0;
    int numNegativeWords = 0;
    char *word;
    char *token;

    token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        word = strtok(token, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    if (words[i].sentiment > 0) {
                        numPositiveWords++;
                    } else {
                        numNegativeWords++;
                    }
                    break;
                }
            }
            if (i == numWords) {
                addWord(word, 0);
            }
            word = strtok(NULL, ",.?!;:");
        }
        token = strtok(NULL, ",.?!;:");
    }

    if (numPositiveWords > numNegativeWords) {
        sentiment = 1;
    } else if (numNegativeWords > numPositiveWords) {
        sentiment = -1;
    } else {
        sentiment = 0;
    }

    return sentiment;
}

int main() {
    char text[1000];
    printf("Enter some text: ");
    fgets(text, sizeof(text), stdin);
    int sentiment = getSentiment(text);
    if (sentiment > 0) {
        printf("The text is positive.\n");
    } else if (sentiment < 0) {
        printf("The text is negative.\n");
    } else {
        printf("The text is neutral.\n");
    }
    return 0;
}