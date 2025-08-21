//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: multivariable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCES 100
#define MAX_WORDS_PER_SENTENCE 50
#define MAX_WORD_LENGTH 20

// Function prototypes
void analyzeSentiment(char sentences[MAX_SENTENCES][MAX_WORD_LENGTH], int count);
void toLowerCase(char *str);
int isPositive(char *word);
int isNegative(char *word);

int main() {
    char input[1000];
    char sentences[MAX_SENTENCES][MAX_WORD_LENGTH];
    int sentenceCount = 0;

    printf("Enter text (end with a single dot on a new line):\n");
    
    // Read multiple sentences
    while (1) {
        fgets(input, sizeof(input), stdin);
        if (strcmp(input, ".\n") == 0) {
            break;
        }
        strcpy(sentences[sentenceCount], input);
        sentenceCount++;
        
        if (sentenceCount >= MAX_SENTENCES) {
            break; // Prevent overflow
        }
    }

    analyzeSentiment(sentences, sentenceCount);
    return 0;
}

void analyzeSentiment(char sentences[MAX_SENTENCES][MAX_WORD_LENGTH], int count) {
    int positiveCount = 0;
    int negativeCount = 0;
    
    for (int i = 0; i < count; i++) {
        char *token = strtok(sentences[i], " \n");
        while (token != NULL) {
            char word[MAX_WORD_LENGTH];
            strcpy(word, token);
            toLowerCase(word);
            
            if (isPositive(word)) {
                positiveCount++;
            } else if (isNegative(word)) {
                negativeCount++;
            }
            token = strtok(NULL, " \n");
        }
    }

    printf("\nSentiment Analysis Results:\n");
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

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isPositive(char *word) {
    const char *positiveWords[] = {"good", "happy", "love", "great", "awesome", "fantastic", "excellent", NULL};
    for (int i = 0; positiveWords[i] != NULL; i++) {
        if (strcmp(word, positiveWords[i]) == 0) {
            return 1; // Word is positive
        }
    }
    return 0; // Word is not positive
}

int isNegative(char *word) {
    const char *negativeWords[] = {"bad", "sad", "hate", "terrible", "awful", "horrible", "worst", NULL};
    for (int i = 0; negativeWords[i] != NULL; i++) {
        if (strcmp(word, negativeWords[i]) == 0) {
            return 1; // Word is negative
        }
    }
    return 0; // Word is not negative
}