//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 256
#define POSITIVE_WORDS 10
#define NEGATIVE_WORDS 10

// Function to initialize arrays of positive and negative words
void initialize_words(char positive[][20], char negative[][20]) {
    // Initialize positive words
    strcpy(positive[0], "love");
    strcpy(positive[1], "joy");
    strcpy(positive[2], "beloved");
    strcpy(positive[3], "sweet");
    strcpy(positive[4], "dear");
    strcpy(positive[5], "beautiful");
    strcpy(positive[6], "happy");
    strcpy(positive[7], "hope");
    strcpy(positive[8], "bliss");
    strcpy(positive[9], "dream");

    // Initialize negative words
    strcpy(negative[0], "hate");
    strcpy(negative[1], "sad");
    strcpy(negative[2], "banished");
    strcpy(negative[3], "dead");
    strcpy(negative[4], "pain");
    strcpy(negative[5], "fear");
    strcpy(negative[6], "lost");
    strcpy(negative[7], "sorrow");
    strcpy(negative[8], "anguish");
    strcpy(negative[9], "despair");
}

// Function to evaluate the sentiment of the input
const char* evaluate_sentiment(char* line, char positive[][20], char negative[][20]) {
    int positive_count = 0;
    int negative_count = 0;

    // Check for positive and negative words in the input
    for (int i = 0; i < POSITIVE_WORDS; i++) {
        if (strstr(line, positive[i]) != NULL) {
            positive_count++;
        }
    }

    for (int i = 0; i < NEGATIVE_WORDS; i++) {
        if (strstr(line, negative[i]) != NULL) {
            negative_count++;
        }
    }

    // Determine overall sentiment
    if (positive_count > negative_count) {
        return "The sentiment swells with love and joy.";
    } else if (negative_count > positive_count) {
        return "Alas! The heart is filled with sorrow and despair.";
    } else {
        return "The sentiment is but a tranquil blank, neither joy nor despair.";
    }
}

int main() {
    char line[MAX_INPUT];
    char positive[POSITIVE_WORDS][20];
    char negative[NEGATIVE_WORDS][20];

    // Initialize the words
    initialize_words(positive, negative);

    printf("Enter a line of thought, noble souls, on love or woe:\n");
    
    // Capture the user's input
    fgets(line, MAX_INPUT, stdin);
    line[strcspn(line, "\n")] = 0; // Remove trailing newline character

    // Evaluate the sentiment of the entered line
    const char* sentiment = evaluate_sentiment(line, positive, negative);
    
    // Print the sentiment result
    printf("%s\n", sentiment);
    
    // Conclusion with a dramatic flair
    printf("O! How the strings of the heart do play in harmony or discord!\n");
    printf("Thus, dear interlocutor, take heed of thy own heart's reflection!\n");

    return 0;
}