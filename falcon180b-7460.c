//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to remove punctuations from a string
void removePunctuations(char *sentence) {
    int i = 0;
    while (sentence[i]) {
        if (!isalnum(sentence[i])) {
            memmove(&sentence[i], &sentence[i+1], strlen(sentence) - i);
        } else {
            i++;
        }
    }
}

// Function to tokenize a sentence into words
void tokenize(char *sentence, char words[][100]) {
    int i = 0;
    char *word;
    word = strtok(sentence, " ");
    while (word!= NULL) {
        strcpy(words[i], word);
        i++;
        word = strtok(NULL, " ");
    }
}

// Function to calculate the sentiment score of a sentence
int calculateSentimentScore(char words[][100]) {
    int i, sentimentScore = 0;
    char *positiveWords[] = {"happy", "joy", "love", "great", "amazing", "awesome", "fantastic", "terrific", "wonderful", "excellent"};
    char *negativeWords[] = {"sad", "hate", "angry", "bad", "terrible", "horrible", "awful", "poor", "disappointing", "unhappy"};

    for (i = 0; i < 10; i++) {
        int j;
        for (j = 0; j < 10; j++) {
            if (!strcmp(words[i], positiveWords[j])) {
                sentimentScore++;
                break;
            }
        }
    }

    for (i = 0; i < 10; i++) {
        int j;
        for (j = 0; j < 10; j++) {
            if (!strcmp(words[i], negativeWords[j])) {
                sentimentScore--;
                break;
            }
        }
    }

    return sentimentScore;
}

int main() {
    char sentence[1000];
    char words[10][100];

    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);

    removePunctuations(sentence);
    tokenize(sentence, words);

    int sentimentScore = calculateSentimentScore(words);

    if (sentimentScore > 0) {
        printf("The sentiment of the sentence is positive.\n");
    } else if (sentimentScore < 0) {
        printf("The sentiment of the sentence is negative.\n");
    } else {
        printf("The sentiment of the sentence is neutral.\n");
    }

    return 0;
}