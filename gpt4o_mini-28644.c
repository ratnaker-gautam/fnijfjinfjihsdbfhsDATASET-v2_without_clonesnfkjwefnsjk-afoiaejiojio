//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_TEXT_LENGTH 1024
#define MAX_POSITIVE_WORDS 10
#define MAX_NEGATIVE_WORDS 10

// Function prototypes
void loadWords(const char *filename, char words[][MAX_WORD_LENGTH], int *count);
void analyzeSentiment(const char *text, char positiveWords[][MAX_WORD_LENGTH], int posCount, char negativeWords[][MAX_WORD_LENGTH], int negCount);
void clearBuffer();

int main() {
    char positiveWords[MAX_POSITIVE_WORDS][MAX_WORD_LENGTH] = { "good", "happy", "joy", "love", "great", "excellent", "wonderful", "fantastic", "positive", "amazing" };
    char negativeWords[MAX_NEGATIVE_WORDS][MAX_WORD_LENGTH] = { "bad", "sad", "hate", "terrible", "awful", "horrible", "negative", "disappoint", "worse", "angry" };

    char text[MAX_TEXT_LENGTH];
    
    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("You can type a sentence or text below and analyze its sentiment.\n");
    printf("Type 'exit' to quit the program.\n");

    while (1) {
        printf("\nEnter your text: ");
        fgets(text, sizeof(text), stdin);
        text[strcspn(text, "\n")] = 0;  // Removing newline character

        if (strcmp(text, "exit") == 0) {
            break;
        }

        analyzeSentiment(text, positiveWords, MAX_POSITIVE_WORDS, negativeWords, MAX_NEGATIVE_WORDS);
    }

    printf("Thank you for using the Sentiment Analysis Tool!\n");
    return 0;
}

void analyzeSentiment(const char *text, char positiveWords[][MAX_WORD_LENGTH], int posCount, char negativeWords[][MAX_WORD_LENGTH], int negCount) {
    int positiveScore = 0;
    int negativeScore = 0;

    // Tokenize the input text
    char *token = strtok((char *)text, " ");
    
    while (token != NULL) {
        for (int i = 0; i < posCount; i++) {
            if (strcasecmp(token, positiveWords[i]) == 0) {
                positiveScore++;
            }
        }
        
        for (int i = 0; i < negCount; i++) {
            if (strcasecmp(token, negativeWords[i]) == 0) {
                negativeScore++;
            }
        }

        token = strtok(NULL, " ");
    }

    printf("Analysis Result:\n");
    printf("Positive words found: %d\n", positiveScore);
    printf("Negative words found: %d\n", negativeScore);

    if (positiveScore > negativeScore) {
        printf("Overall sentiment: Positive\n");
    } else if (negativeScore > positiveScore) {
        printf("Overall sentiment: Negative\n");
    } else {
        printf("Overall sentiment: Neutral\n");
    }
}

void clearBuffer() {
    // This function clears the input buffer if needed (not used in this snippet)
}