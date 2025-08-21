//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_INPUT_LENGTH 1000
#define MAX_WORDS 100

// Function to load words from a file into an array
int load_words(const char *filename, char words[MAX_WORDS][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return -1;
    }

    int count = 0;
    while (fgets(words[count], MAX_WORD_LENGTH, file) != NULL && count < MAX_WORDS) {
        words[count][strcspn(words[count], "\n")] = 0; // Remove newline
        count++;
    }
    
    fclose(file);
    return count;
}

// Function to compute sentiment
void analyze_sentiment(char *input, char positive_words[MAX_WORDS][MAX_WORD_LENGTH], int pos_count, 
                       char negative_words[MAX_WORDS][MAX_WORD_LENGTH], int neg_count) {
    char *token = strtok(input, " ");
    int positive_count = 0;
    int negative_count = 0;

    while (token != NULL) {
        for (int i = 0; i < pos_count; i++) {
            if (strcmp(token, positive_words[i]) == 0) {
                positive_count++;
            }
        }
        for (int i = 0; i < neg_count; i++) {
            if (strcmp(token, negative_words[i]) == 0) {
                negative_count++;
            }
        }
        token = strtok(NULL, " ");
    }

    printf("Sentiment Analysis Results:\n");
    printf("Positive Words: %d\n", positive_count);
    printf("Negative Words: %d\n", negative_count);
    if (positive_count > negative_count) {
        printf("Overall Sentiment: Positive\n");
    } else if (negative_count > positive_count) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

int main() {
    char positive_words[MAX_WORDS][MAX_WORD_LENGTH];
    char negative_words[MAX_WORDS][MAX_WORD_LENGTH];

    int pos_count = load_words("positive.txt", positive_words);
    int neg_count = load_words("negative.txt", negative_words);

    if (pos_count == -1 || neg_count == -1) {
        return 1; // error loading words
    }

    char input[MAX_INPUT_LENGTH];
    printf("Enter a sentence for sentiment analysis:\n");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    
    // Analyzing the sentiment of the input
    analyze_sentiment(input, positive_words, pos_count, negative_words, neg_count);
    
    return 0;
}