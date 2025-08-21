//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 256
#define MAX_WORDS 100
#define MAX_POSITIVE_WORDS 50
#define MAX_NEGATIVE_WORDS 50

const char *positiveWords[MAX_POSITIVE_WORDS] = {
    "good", "great", "excellent", "amazing", "happy", "love", "wonderful", 
    "positive", "fantastic", "joy", "delight", "brilliant", "cheerful",
    "nice", "awesome", "best", "success", "friendly", "kind", "victorious"
};

const char *negativeWords[MAX_NEGATIVE_WORDS] = {
    "bad", "terrible", "awful", "horrible", "sad", "hate", "worst", 
    "negative", "failure", "angry", "disappointed", "frustrated",
    "sorrow", "pain", "miserable", "disaster", "hurt", "despair", 
    "unhappy", "gloomy"
};

int isWordInList(const char *word, const char *wordList[], int listSize) {
    for (int i = 0; i < listSize; i++) {
        if (strcasecmp(word, wordList[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void analyzeSentiment(const char *sentence) {
    char *words[MAX_WORDS];
    char temporary[MAX_SENTENCE_LENGTH];
    int positiveCount = 0, negativeCount = 0;

    strcpy(temporary, sentence);
    char *token = strtok(temporary, " ");
    int wordIndex = 0;

    while (token != NULL && wordIndex < MAX_WORDS) {
        // Convert to lowercase
        for (int i = 0; token[i]; i++) {
            token[i] = tolower(token[i]);
        }
        words[wordIndex++] = token;
        token = strtok(NULL, " ");
    }

    for (int i = 0; i < wordIndex; i++) {
        if (isWordInList(words[i], positiveWords, MAX_POSITIVE_WORDS)) {
            positiveCount++;
        } else if (isWordInList(words[i], negativeWords, MAX_NEGATIVE_WORDS)) {
            negativeCount++;
        }
    }

    printf("Analysis Result:\n");
    printf("Positive Words: %d\n", positiveCount);
    printf("Negative Words: %d\n", negativeCount);

    if (positiveCount > negativeCount) {
        printf("Overall Sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Please enter a sentence for analysis: ");
    
    fgets(sentence, sizeof(sentence), stdin);
    sentence[strcspn(sentence, "\n")] = 0;  // Remove the newline character from input

    analyzeSentiment(sentence);

    return 0;
}