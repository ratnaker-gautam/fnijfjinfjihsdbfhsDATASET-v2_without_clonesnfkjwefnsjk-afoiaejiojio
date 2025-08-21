//Falcon2-11B DATASET v1.0 Category: Sentiment analysis tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_GRAM 2

// Define the n-grams for positive and negative sentiment
static char ngrams[MAX_GRAM][MAX_WORD_LEN][MAX_WORD_LEN] = {
    {"great", "good", "nice", "fantastic"},
    {"bad", "awful", "horrible", "terrible"}
};

// Function to calculate the sentiment score for a given sentence
int calculateSentiment(char* sentence) {
    // Initialize sentiment score to 0
    int sentiment = 0;

    // Iterate over each word in the sentence
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        // Convert word to lowercase
        for (int i = 0; i < strlen(word); i++)
            word[i] = tolower(word[i]);

        // Find the n-grams in the sentence
        int gram = 0;
        for (int i = 0; i < MAX_GRAM; i++) {
            int j = 0;
            while (j < MAX_WORD_LEN && i >= 0 && gram < MAX_GRAM) {
                // Check if the current word matches the n-gram
                if (strcmp(ngrams[i][j], word) == 0) {
                    // Increment sentiment score based on the n-gram
                    if (i == 0)
                        sentiment += 2;
                    else
                        sentiment += 1;
                }
                j++;
            }
            gram++;
        }

        // Move to the next word in the sentence
        word = strtok(NULL, " ");
    }

    return sentiment;
}

// Function to print the sentiment score
void printSentiment(int sentiment) {
    // Determine the sentiment based on the score
    if (sentiment > 0)
        printf("Positive\n");
    else if (sentiment < 0)
        printf("Negative\n");
    else
        printf("Neutral\n");
}

int main() {
    char sentence[MAX_WORD_LEN];

    // Read input sentence from user
    printf("Enter a sentence: ");
    fgets(sentence, MAX_WORD_LEN, stdin);

    // Remove newline character from input sentence
    sentence[strcspn(sentence, "\n")] = '\0';

    // Calculate sentiment score
    int sentiment = calculateSentiment(sentence);

    // Print sentiment score
    printSentiment(sentiment);

    return 0;
}