//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCES 100
#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int sentimentValue; // 1 for positive, -1 for negative, 0 for neutral
} WordEntry;

WordEntry sentimentDictionary[] = {
    {"happy", 1},
    {"joy", 1},
    {"good", 1},
    {"great", 1},
    {"love", 1},
    {"excellent", 1},
    {"fantastic", 1},
    {"bad", -1},
    {"sad", -1},
    {"hate", -1},
    {"terrible", -1},
    {"awful", -1},
    {"ok", 0},
    {"fine", 0},
    {"neutral", 0}
};

int dictionarySize = sizeof(sentimentDictionary) / sizeof(sentimentDictionary[0]);

void clearBuffer() {
    while (getchar() != '\n');
}

void populateWords(char *sentence, char words[MAX_WORDS][MAX_WORD_LENGTH], int *wordCount) {
    char *token = strtok(sentence, " ");
    *wordCount = 0;

    while (token != NULL && *wordCount < MAX_WORDS) {
        strncpy(words[*wordCount], token, MAX_WORD_LENGTH);
        words[*wordCount][MAX_WORD_LENGTH - 1] = '\0'; // Null-terminate
        (*wordCount)++;
        token = strtok(NULL, " ");
    }
}

int getSentimentValue(char *word) {
    for (int i = 0; i < dictionarySize; i++) {
        if (strcmp(word, sentimentDictionary[i].word) == 0) {
            return sentimentDictionary[i].sentimentValue;
        }
    }
    return 0; // Return neutral if not found
}

void analyzeSentiment(char *sentence) {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int wordCount = 0;
    populateWords(sentence, words, &wordCount);

    int totalSentiment = 0;

    printf("Analyzing Sentiment for: \"%s\"\n", sentence);
    for (int i = 0; i < wordCount; i++) {
        int sentimentValue = getSentimentValue(words[i]);
        totalSentiment += sentimentValue;

        if (sentimentValue > 0) {
            printf("Word: '%s' - Positive sentiment (%d)\n", words[i], sentimentValue);
        } else if (sentimentValue < 0) {
            printf("Word: '%s' - Negative sentiment (%d)\n", words[i], sentimentValue);
        } else {
            printf("Word: '%s' - Neutral sentiment (%d)\n", words[i], sentimentValue);
        }
    }

    if (totalSentiment > 0) {
        printf("Overall Sentiment: Positive\n");
    } else if (totalSentiment < 0) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

int main() {
    char sentence[256];
    printf("Welcome to the C Sentiment Analysis Tool!\n");
    
    while (1) {
        printf("Enter a sentence (or type 'exit' to quit): ");
        fgets(sentence, sizeof(sentence), stdin);
        
        // Remove trailing newline
        size_t len = strlen(sentence);
        if (len > 0 && sentence[len - 1] == '\n') {
            sentence[len - 1] = '\0';
        }

        if (strcmp(sentence, "exit") == 0) {
            break;
        }

        analyzeSentiment(sentence);
    }

    printf("Thank you for using the tool. Goodbye!\n");
    return 0;
}