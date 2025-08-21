//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the sentiment scores for each word
const int SENTIMENT_SCORES[256] = {
    /***************************/
    /*  (A) -> POSITIVE SCORES */
    /***************************/
    [1<<'a'] = 1, /* 'a' in ASCII */
    [1<<'b'] = 2,
    [1<<'c'] = 3,
    [1<<'d'] = 4,
    // .... add more


    /***************************/
    /*  (B) -> NEGATIVE SCORES */
    /***************************/
    [1<<'x'] = -1, /* 'x' in ASCII */
    [1<<'y'] = -2,
    [1<<'z'] = -3,
    // .... add more
};

// Calculate the sentiment score for a given sentence
int calculate_sentiment(const char *sentence) {
    int score = 0;
    for (int i = 0; sentence[i] != '\0'; i++) {
        score += SENTIMENT_SCORES[1<<sentence[i]];
    }
    return score;
}

// Main function
int main() {
    // Get the sentence from the user
    char sentence[1024];
    printf("Enter a sentence: ");
    scanf("%[^\n]%*c", sentence);

    // Calculate the sentiment score
    int score = calculate_sentiment(sentence);

    // Print the sentiment score
    if (score > 0) {
        printf("The sentence is positive with a score of %d\n", score);
    } else if (score < 0) {
        printf("The sentence is negative with a score of %d\n", score);
    } else {
        printf("The sentence is neutral with a score of %d\n", score);
    }

    return 0;
}