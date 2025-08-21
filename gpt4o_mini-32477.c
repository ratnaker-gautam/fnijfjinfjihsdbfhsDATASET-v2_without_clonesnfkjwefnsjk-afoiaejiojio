//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define POSITIVE_WORDS 10
#define NEGATIVE_WORDS 10
#define MAX_WORD_LENGTH 100
#define BUFFER_SIZE 1024

// Array of positive and negative words
const char *positive_words[POSITIVE_WORDS] = {
    "happy", "joy", "love", "excellent", "fantastic",
    "great", "wonderful", "amazing", "positive", "success"
};

const char *negative_words[NEGATIVE_WORDS] = {
    "sad", "hate", "terrible", "bad", "awful",
    "dismal", "unhappy", "failure", "negative", "horrible"
};

// Function to check if a word is positive
int is_positive(const char *word) {
    for (int i = 0; i < POSITIVE_WORDS; i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1; // Found a positive word
        }
    }
    return 0; // Not a positive word
}

// Function to check if a word is negative
int is_negative(const char *word) {
    for (int i = 0; i < NEGATIVE_WORDS; i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return 1; // Found a negative word
        }
    }
    return 0; // Not a negative word
}

// Main function
int main() {
    char input[BUFFER_SIZE];
    int positive_count = 0;
    int negative_count = 0;

    // Introduce a level of paranoia to the user
    printf("Input your text for sentiment analysis (enter 'exit' to quit):\n");

    while (1) {
        // Read input from user
        if (fgets(input, BUFFER_SIZE, stdin) == NULL) {
            fprintf(stderr, "Error reading input. Is someone watching?\n");
            continue; // Back to the start, undetected
        }

        // Condition for terminating
        if (strcmp(input, "exit\n") == 0) {
            break; // Time to escape, they are onto us!
        }

        // Tokenize the input into words
        char *word = strtok(input, " \n");
        while (word != NULL) {
            // Dangerous territory; every word is a suspect
            if (is_positive(word)) {
                positive_count++;
            } else if (is_negative(word)) {
                negative_count++;
            } else {
                printf("Warning: Unknown word '%s' detected! Are you sure about this?\n", word);
            }
            word = strtok(NULL, " \n"); // Go deeper into the digital maze
        }

        // Report the findings, but can we trust our own findings?
        printf("Analysis complete. Positive words: %d, Negative words: %d\n", positive_count, negative_count);
        if (positive_count > negative_count) {
            printf("Sentiment: Overall Positive. But be cautious, the data might be tampered with!\n");
        } else if (negative_count > positive_count) {
            printf("Sentiment: Overall Negative. Beware, the negativity might be an elaborate ruse!\n");
        } else {
            printf("Sentiment: Neutral. But neutrality could just be a cover-up!\n");
        }

        // Reset counts for next analysis - no one can accuse us of being stagnant!
        positive_count = 0;
        negative_count = 0; 
    }

    printf("Exiting the program. Keep your data safe from prying eyes!\n");
    return 0;
}