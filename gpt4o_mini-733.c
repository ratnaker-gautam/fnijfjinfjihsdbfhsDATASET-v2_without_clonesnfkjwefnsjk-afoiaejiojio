//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORDS 50
#define MAX_LENGTH 256

const char *positiveWords[] = {"good", "happy", "joy", "great", "excellent", "love", "awesome", "fantastic", "amazing"};
const char *negativeWords[] = {"bad", "sad", "hate", "terrible", "awful", "horrible", "worst", "dislike", "angry"};

int isPositive(const char *word) {
    for (int i = 0; i < sizeof(positiveWords)/sizeof(positiveWords[0]); i++) {
        if (strcmp(word, positiveWords[i]) == 0)
            return 1;
    }
    return 0;
}

int isNegative(const char *word) {
    for (int i = 0; i < sizeof(negativeWords)/sizeof(negativeWords[0]); i++) {
        if (strcmp(word, negativeWords[i]) == 0)
            return 1;
    }
    return 0;
}

void analyzeSentiment(const char sentences[MAX_SENTENCES][MAX_LENGTH], int sentenceCount) {
    for (int i = 0; i < sentenceCount; i++) {
        const char *sentence = sentences[i];
        char *word;
        int positiveCount = 0;
        int negativeCount = 0;

        word = strtok(sentence, " ");
        while (word != NULL) {
            if (isPositive(word)) positiveCount++;
            else if (isNegative(word)) negativeCount++;
            word = strtok(NULL, " ");
        }

        printf("Sentence: \"%s\"\n", sentences[i]);
        printf("Positive words: %d, Negative words: %d\n", positiveCount, negativeCount);

        if (positiveCount > negativeCount) {
            printf("Sentiment: Positive\n\n");
        } else if (negativeCount > positiveCount) {
            printf("Sentiment: Negative\n\n");
        } else {
            printf("Sentiment: Neutral\n\n");
        }
    }
}

int main() {
    char sentences[MAX_SENTENCES][MAX_LENGTH];
    int sentenceCount = 0;

    printf("Enter sentences for sentiment analysis (empty line to finish):\n");
    while (sentenceCount < MAX_SENTENCES) {
        fgets(sentences[sentenceCount], MAX_LENGTH, stdin);
        sentences[sentenceCount][strcspn(sentences[sentenceCount], "\n")] = 0; // Remove newline
        if (strcmp(sentences[sentenceCount], "") == 0)
            break; // Stop input on empty line
        sentenceCount++;
    }

    analyzeSentiment(sentences, sentenceCount);

    return 0;
}