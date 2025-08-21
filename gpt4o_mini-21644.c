//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int sentimentScore;
} WordSentiment;

WordSentiment sentimentDictionary[MAX_WORDS] = {
    {"joy", 1},
    {"happy", 1},
    {"love", 1},
    {"great", 1},
    {"excellent", 1},
    {"wonderful", 1},
    {"sad", -1},
    {"angry", -1},
    {"hate", -1},
    {"terrible", -1},
    {"bad", -1},
    {"disappointed", -1}
};

int countWords(char *text) {
    int count = 0;
    char *token = strtok(text, " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

void transformToLowercase(char *text) {
    for (int i = 0; text[i]; i++) {
        text[i] = tolower(text[i]);
    }
}

int getSentimentScore(char *word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(sentimentDictionary[i].word, word) == 0) {
            return sentimentDictionary[i].sentimentScore;
        }
    }
    return 0; // Neutral sentiment for unknown words
}

void analyzeSentiment(char *text, int *positiveCount, int *negativeCount) {
    char *token = strtok(text, " ");
    while (token != NULL) {
        int score = getSentimentScore(token);
        if (score > 0) {
            (*positiveCount)++;
        } else if (score < 0) {
            (*negativeCount)++;
        }
        token = strtok(NULL, " ");
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    int positiveCount = 0, negativeCount = 0;

    printf("Hark! Enter thy words to know their sentiment:\n");
    fgets(text, sizeof(text), stdin);
    
    transformToLowercase(text); // Ensure case insensitivity
    int wordCount = countWords(text);
    
    analyzeSentiment(text, &positiveCount, &negativeCount);

    printf("\n'The sentiment analysis reveals thus: \n");
    printf("Total Words Counted: %d\n", wordCount);
    printf("Positive Sentiments Found: %d\n", positiveCount);
    printf("Negative Sentiments Found: %d\n", negativeCount);
    
    if (positiveCount > negativeCount) {
        printf("The general feeling is of joy and delight!\n");
    } else if (negativeCount > positiveCount) {
        printf("Alas! The mood is marred with sorrow and ire!\n");
    } else {
        printf("A neutral stance doth prevail amidst thine words.\n");
    }

    printf("Fare thee well, may your words be ever fair!\n");
    return 0;
}