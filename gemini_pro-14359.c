//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

const char *positiveWords[] = {
    "good", "great", "excellent", "wonderful", "awesome",
    "fantastic", "superb", "brilliant", "marvelous", "splendid"
};

const char *negativeWords[] = {
    "bad", "terrible", "awful", "horrible", "dreadful",
    "atrocious", "abysmal", "deplorable", "lamentable", "pitiful"
};

int main() {
    // Get the text to analyze from the user.
    char text[10000];
    printf("Enter the text to analyze: ");
    fgets(text, sizeof(text), stdin);

    // Tokenize the text into words.
    Word words[MAX_WORDS];
    int numWords = 0;
    char *token = strtok(text, " \n\t,.!?;:;");
    while (token != NULL) {
        if (numWords < MAX_WORDS) {
            strcpy(words[numWords].word, token);
            words[numWords].count = 0;
            numWords++;
        }
        token = strtok(NULL, " \n\t,.!?;:;");
    }

    // Count the occurrences of each word.
    for (int i = 0; i < numWords; i++) {
        for (int j = 0; j < strlen(words[i].word); j++) {
            words[i].word[j] = tolower(words[i].word[j]);
        }
        for (int k = 0; k < numWords; k++) {
            if (strcmp(words[i].word, words[k].word) == 0) {
                words[k].count++;
            }
        }
    }

    // Calculate the sentiment score.
    int sentimentScore = 0;
    for (int i = 0; i < numWords; i++) {
        for (int j = 0; j < sizeof(positiveWords) / sizeof(char *); j++) {
            if (strcmp(words[i].word, positiveWords[j]) == 0) {
                sentimentScore += words[i].count;
            }
        }
        for (int k = 0; k < sizeof(negativeWords) / sizeof(char *); k++) {
            if (strcmp(words[i].word, negativeWords[k]) == 0) {
                sentimentScore -= words[i].count;
            }
        }
    }

    // Print the sentiment score.
    if (sentimentScore > 0) {
        printf("The sentiment score is positive.\n");
    } else if (sentimentScore < 0) {
        printf("The sentiment score is negative.\n");
    } else {
        printf("The sentiment score is neutral.\n");
    }

    return 0;
}