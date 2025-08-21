//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCES 100
#define MAX_WORDS 500
#define MAX_WORD_LENGTH 50
#define POSITIVE_WORDS_FILE "positive-words.txt"
#define NEGATIVE_WORDS_FILE "negative-words.txt"

void loadWordList(const char *filename, char words[][MAX_WORD_LENGTH], int *count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    while (fgets(words[*count], MAX_WORD_LENGTH, file) != NULL) {
        words[*count][strcspn(words[*count], "\n")] = 0; // Remove new line character
        (*count)++;
    }

    fclose(file);
}

int isPositive(const char *word, char positiveWords[][MAX_WORD_LENGTH], int posCount) {
    for (int i = 0; i < posCount; i++) {
        if (strcasecmp(word, positiveWords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int isNegative(const char *word, char negativeWords[][MAX_WORD_LENGTH], int negCount) {
    for (int i = 0; i < negCount; i++) {
        if (strcasecmp(word, negativeWords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void analyzeSentiment(const char *input, char positiveWords[][MAX_WORD_LENGTH], int posCount,
                      char negativeWords[][MAX_WORD_LENGTH], int negCount) {
    char *sentence[MAX_SENTENCES];
    char *word;
    int posScore = 0, negScore = 0;

    // Tokenize the input into sentences
    char *inputCopy = strdup(input);
    word = strtok(inputCopy, ".!?");
    
    while (word != NULL) {
        sentence[posScore + negScore] = word;
        posScore += isPositive(word, positiveWords, posCount);
        negScore += isNegative(word, negativeWords, negCount);
        word = strtok(NULL, ".!?");
    }

    // Calculate overall sentiment
    printf("Sentiment Analysis Report:\n");
    printf("Total Positive Sentences: %d\n", posScore);
    printf("Total Negative Sentences: %d\n", negScore);
    printf("Overall Sentiment Score: %d\n", posScore - negScore);

    if (posScore > negScore) {
        printf("The overall sentiment is positive.\n");
    } else if (negScore > posScore) {
        printf("The overall sentiment is negative.\n");
    } else {
        printf("The overall sentiment is neutral.\n");
    }

    free(inputCopy);
}

int main() {
    char positiveWords[MAX_WORDS][MAX_WORD_LENGTH];
    char negativeWords[MAX_WORDS][MAX_WORD_LENGTH];
    int posCount, negCount;

    loadWordList(POSITIVE_WORDS_FILE, positiveWords, &posCount);
    loadWordList(NEGATIVE_WORDS_FILE, negativeWords, &negCount);

    char input[1024];
    printf("Enter a text for sentiment analysis (ending with 'exit'):\n");
    
    while (1) {
        fgets(input, sizeof(input), stdin);
        if (strcmp(input, "exit\n") == 0) {
            break;
        }
        
        analyzeSentiment(input, positiveWords, posCount, negativeWords, negCount);
    }

    return 0;
}