//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the sentiment scores for each word
static const int SENTIMENT_SCORES[] = {
    [0] = 0,  // "a"
    [1] = 1,  // "an"
    [2] = -1, // "and"
    [3] = 1,  // "the"
    [4] = -1, // "but"
    [5] = 1,  // "or"
    [6] = -1, // "nor"
    [7] = 1,  // "for"
    [8] = -1, // "nor"
    [9] = 1,  // "yet"
    [10] = -1, // "so"
    [11] = 1,  // "too"
    [12] = -1, // "either"
    [13] = 1,  // "neither"
    [14] = -1, // "both"
    [15] = 1,  // "all"
    [16] = -1, // "any"
    [17] = 1,  // "some"
    [18] = -1, // "none"
    [19] = 1,  // "every"
    [20] = -1, // "no"
    [21] = 1,  // "one"
    [22] = -1, // "two"
    [23] = 1,  // "three"
    [24] = -1, // "four"
    [25] = 1,  // "five"
    [26] = -1, // "six"
    [27] = 1,  // "seven"
    [28] = -1, // "eight"
    [29] = 1,  // "nine"
    [30] = -1, // "ten"
};

// Return the sentiment score for a given word
static int get_sentiment_score(const char *word) {
    int index = word[0] - 'a';
    if (index < 0 || index >= sizeof(SENTIMENT_SCORES) / sizeof(SENTIMENT_SCORES[0])) {
        return 0;
    }
    return SENTIMENT_SCORES[index];
}

// Analyze the sentiment of a given text
int main() {
    // Get the text to analyze from the user
    char text[1024];
    printf("Enter the text to analyze: ");
    fgets(text, sizeof(text), stdin);

    // Tokenize the text into words
    char *words[1024];
    int num_words = 0;
    char *word = strtok(text, " ");
    while (word != NULL) {
        words[num_words++] = word;
        word = strtok(NULL, " ");
    }

    // Calculate the sentiment score for each word
    int sentiment_score = 0;
    for (int i = 0; i < num_words; i++) {
        sentiment_score += get_sentiment_score(words[i]);
    }

    // Print the sentiment score
    printf("The sentiment score is: %d\n", sentiment_score);

    return 0;
}