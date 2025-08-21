//Code Llama-13B DATASET v1.0 Category: Sentiment analysis tool ; Style: immersive
// Sentiment Analysis Tool
// Immersive Style

#include <stdio.h>
#include <string.h>

// Structure to hold sentiment analysis results
struct Sentiment {
    float positive;
    float negative;
    float neutral;
};

// Function to perform sentiment analysis on a sentence
struct Sentiment analyzeSentiment(char *sentence) {
    struct Sentiment sentiment;
    sentiment.positive = 0;
    sentiment.negative = 0;
    sentiment.neutral = 0;

    // Iterate over each word in the sentence
    char *word = strtok(sentence, " ");
    while (word != NULL) {
        // Check if the word is a positive word
        if (strcmp(word, "great") == 0 || strcmp(word, "amazing") == 0 || strcmp(word, "awesome") == 0 || strcmp(word, "fantastic") == 0 || strcmp(word, "excellent") == 0) {
            sentiment.positive += 1;
        }
        // Check if the word is a negative word
        else if (strcmp(word, "bad") == 0 || strcmp(word, "terrible") == 0 || strcmp(word, "horrible") == 0 || strcmp(word, "awful") == 0 || strcmp(word, "disgusting") == 0) {
            sentiment.negative += 1;
        }
        // Check if the word is a neutral word
        else if (strcmp(word, "good") == 0 || strcmp(word, "nice") == 0 || strcmp(word, "okay") == 0 || strcmp(word, "fine") == 0 || strcmp(word, "alright") == 0) {
            sentiment.neutral += 1;
        }
        // Move to the next word
        word = strtok(NULL, " ");
    }

    return sentiment;
}

int main() {
    // Get input sentence
    char sentence[100];
    printf("Enter a sentence: ");
    fgets(sentence, 100, stdin);

    // Perform sentiment analysis
    struct Sentiment sentiment = analyzeSentiment(sentence);

    // Print the results
    printf("Positive: %f\n", sentiment.positive);
    printf("Negative: %f\n", sentiment.negative);
    printf("Neutral: %f\n", sentiment.neutral);

    return 0;
}