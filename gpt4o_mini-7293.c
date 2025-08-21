//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCES 100
#define MAX_LENGTH 256
#define POSITIVE_WORDS 5
#define NEGATIVE_WORDS 5

const char *positiveWords[POSITIVE_WORDS] = {
    "happy", "joy", "love", "fantastic", "great"
};

const char *negativeWords[NEGATIVE_WORDS] = {
    "sad", "hate", "terrible", "bad", "awful"
};

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isPositiveWord(const char *word) {
    for (int i = 0; i < POSITIVE_WORDS; i++) {
        if (strcmp(word, positiveWords[i]) == 0) {
            return 1; // Positive word found
        }
    }
    return 0; // No positive word found
}

int isNegativeWord(const char *word) {
    for (int i = 0; i < NEGATIVE_WORDS; i++) {
        if (strcmp(word, negativeWords[i]) == 0) {
            return 1; // Negative word found
        }
    }
    return 0; // No negative word found
}

void analyzeSentiment(const char *sentence) {
    char tempSentence[MAX_LENGTH];
    strcpy(tempSentence, sentence);
    
    char *word = strtok(tempSentence, " ");
    int positiveCount = 0;
    int negativeCount = 0;

    while (word != NULL) {
        toLowerCase(word);
        if (isPositiveWord(word)) {
            positiveCount++;
        } else if (isNegativeWord(word)) {
            negativeCount++;
        }
        word = strtok(NULL, " ");
    }

    if (positiveCount > negativeCount) {
        printf("Sentiment: Positive 😊\n");
    } else if (negativeCount > positiveCount) {
        printf("Sentiment: Negative 😞\n");
    } else {
        printf("Sentiment: Neutral 😐\n");
    }
}

int main() {
    char sentences[MAX_SENTENCES][MAX_LENGTH];
    int sentenceCount = 0;

    printf("Welcome to the Happy Sentiment Analysis Tool! 🎉\n");
    printf("Please enter up to %d sentences (type 'exit' to finish):\n", MAX_SENTENCES);

    while (sentenceCount < MAX_SENTENCES) {
        printf("Enter sentence %d: ", sentenceCount + 1);
        fgets(sentences[sentenceCount], MAX_LENGTH, stdin);
        
        // Remove newline character from input
        sentences[sentenceCount][strcspn(sentences[sentenceCount], "\n")] = 0;

        if (strcmp(sentences[sentenceCount], "exit") == 0) {
            break;
        }

        analyzeSentiment(sentences[sentenceCount]);
        sentenceCount++;
    }

    printf("\nThank you for using the Happy Sentiment Analysis Tool! Bye! 👋\n");
    return 0;
}