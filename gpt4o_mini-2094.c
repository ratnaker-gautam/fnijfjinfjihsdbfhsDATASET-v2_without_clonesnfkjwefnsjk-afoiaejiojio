//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1024
#define POSITIVE_WORDS_FILE "positive-words.txt"
#define NEGATIVE_WORDS_FILE "negative-words.txt"

struct SentimentAnalysis {
    char positiveWords[100][50];
    char negativeWords[100][50];
    int positiveCount;
    int negativeCount;
};

// Function to load words from a file into an array
int loadWords(const char* filename, char words[][50], int maxWords) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file: %s\n", filename);
        return 0;
    }

    int count = 0;
    while (count < maxWords && fscanf(file, "%49s", words[count]) == 1) {
        count++;
    }
    fclose(file);
    return count;
}

// Function to analyze sentiment of the input text
void analyzeSentiment(struct SentimentAnalysis* analyzer, const char* text) {
    char *token = strtok(text, " ,.!?;");
    while (token) {
        for (int i = 0; i < analyzer->positiveCount; i++) {
            if (strcmp(token, analyzer->positiveWords[i]) == 0) {
                analyzer->positiveCount++;
                break;
            }
        }

        for (int i = 0; i < analyzer->negativeCount; i++) {
            if (strcmp(token, analyzer->negativeWords[i]) == 0) {
                analyzer->negativeCount++;
                break;
            }
        }
        
        token = strtok(NULL, " ,.!?;");
    }
}

// Function to print the analysis result
void printResults(int posCount, int negCount) {
    printf("\nSentiment Analysis Results:\n");
    printf("Positive Words Count: %d\n", posCount);
    printf("Negative Words Count: %d\n", negCount);

    if (posCount > negCount) {
        printf("Overall Sentiment: Positive\n");
    } else if (negCount > posCount) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

int main() {
    struct SentimentAnalysis analyzer;
    analyzer.positiveCount = loadWords(POSITIVE_WORDS_FILE, analyzer.positiveWords, 100);
    analyzer.negativeCount = loadWords(NEGATIVE_WORDS_FILE, analyzer.negativeWords, 100);

    char text[MAX_TEXT_LENGTH];

    printf("Enter text for sentiment analysis (max %d characters):\n", MAX_TEXT_LENGTH);
    fgets(text, sizeof(text), stdin);

    // Reset counts for a new analysis
    analyzer.positiveCount = 0;
    analyzer.negativeCount = 0;

    analyzeSentiment(&analyzer, text);
    printResults(analyzer.positiveCount, analyzer.negativeCount);

    return 0;
}