//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1024

// Initialize the sentiment lexicon
char *positive_words[] = {"good", "great", "excellent", "awesome", "superb"};
char *negative_words[] = {"bad", "terrible", "horrible", "awful", "dreadful"};

// Function to analyze the sentiment of a sentence
int analyze_sentiment(char *sentence) {
    int i, j;
    int positive_count = 0;
    int negative_count = 0;

    // Tokenize the sentence into words
    char *words[MAX_SENTENCE_LENGTH];
    char *word = strtok(sentence, " ");
    for (i = 0; word != NULL; i++) {
        words[i] = word;
        word = strtok(NULL, " ");
    }

    // Count the number of positive and negative words in the sentence
    for (i = 0; i < i; i++) {
        for (j = 0; j < 5; j++) {
            if (strcmp(words[i], positive_words[j]) == 0) {
                positive_count++;
            } else if (strcmp(words[i], negative_words[j]) == 0) {
                negative_count++;
            }
        }
    }

    // Return the sentiment score (positive_count - negative_count)
    return positive_count - negative_count;
}

int main() {
    // Get the input sentence from the user
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Analyze the sentiment of the sentence
    int sentiment_score = analyze_sentiment(sentence);

    // Print the sentiment score
    printf("Sentiment score: %d\n", sentiment_score);

    return 0;
}