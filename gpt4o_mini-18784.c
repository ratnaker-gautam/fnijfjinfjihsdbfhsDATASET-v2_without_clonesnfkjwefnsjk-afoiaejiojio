//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define POSITIVE_WORDS_SIZE 5
#define NEGATIVE_WORDS_SIZE 5

// Function prototypes
void analyzeSentiment(const char* sentence);
int isPositiveWord(const char* word);
int isNegativeWord(const char* word);
void loadSentimentWords(char positiveWords[][MAX_WORD_LENGTH], char negativeWords[][MAX_WORD_LENGTH]);
void strtolower(char* str);

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    // Greetings to the user 
    printf("Welcome to the C Sentiment Analysis Tool!\n");
    printf("Type a sentence and see what it feels like!\n");

    while (1) {
        // Ask the user for input
        printf("Enter a sentence (type 'exit' to quit): ");
        fgets(sentence, sizeof(sentence), stdin);
        
        // Remove newline character
        size_t len = strlen(sentence);
        if (len > 0 && sentence[len - 1] == '\n') {
            sentence[len - 1] = '\0';
        }

        // Exit condition
        if (strcmp(sentence, "exit") == 0) {
            break;
        }

        // Analyze the sentiment of the given sentence
        analyzeSentiment(sentence);
    }

    printf("Thank you for using the Sentiment Analysis Tool! Goodbye!\n");
    return 0;
}

void analyzeSentiment(const char* sentence) {
    char positiveWords[POSITIVE_WORDS_SIZE][MAX_WORD_LENGTH];
    char negativeWords[NEGATIVE_WORDS_SIZE][MAX_WORD_LENGTH];
    loadSentimentWords(positiveWords, negativeWords);

    char word[MAX_WORD_LENGTH];
    int positiveCount = 0;
    int negativeCount = 0;

    const char* p = strtok(strdup(sentence), " ");
    while (p != NULL) {
        strcpy(word, p);
        strtolower(word);

        if (isPositiveWord(word)) {
            positiveCount++;
        } else if (isNegativeWord(word)) {
            negativeCount++;
        }

        p = strtok(NULL, " ");
    }
    
    // Output the sentiment analysis result
    printf("Sentiment Analysis Result:\n");
    printf("Positive Words Count: %d\n", positiveCount);
    printf("Negative Words Count: %d\n", negativeCount);

    if (positiveCount > negativeCount) {
        printf("Overall Sentiment: Positive 😊\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall Sentiment: Negative ☹️\n");
    } else {
        printf("Overall Sentiment: Neutral 😐\n");
    }
}

int isPositiveWord(const char* word) {
    const char* positiveWords[POSITIVE_WORDS_SIZE] = {
        "happy", "good", "great", "love", "excellent"
    };

    for (int i = 0; i < POSITIVE_WORDS_SIZE; i++) {
        if (strcmp(word, positiveWords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int isNegativeWord(const char* word) {
    const char* negativeWords[NEGATIVE_WORDS_SIZE] = {
        "sad", "bad", "terrible", "hate", "awful"
    };

    for (int i = 0; i < NEGATIVE_WORDS_SIZE; i++) {
        if (strcmp(word, negativeWords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void loadSentimentWords(char positiveWords[][MAX_WORD_LENGTH], char negativeWords[][MAX_WORD_LENGTH]) {
    strcpy(positiveWords[0], "happy");
    strcpy(positiveWords[1], "good");
    strcpy(positiveWords[2], "great");
    strcpy(positiveWords[3], "love");
    strcpy(positiveWords[4], "excellent");

    strcpy(negativeWords[0], "sad");
    strcpy(negativeWords[1], "bad");
    strcpy(negativeWords[2], "terrible");
    strcpy(negativeWords[3], "hate");
    strcpy(negativeWords[4], "awful");
}

void strtolower(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}