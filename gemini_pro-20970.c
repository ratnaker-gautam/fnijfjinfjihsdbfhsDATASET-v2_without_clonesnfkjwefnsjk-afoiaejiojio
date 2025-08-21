//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A joyful sentiment analysis tool to brighten your day!

// A lexicon of cheerful words
char *cheerful_words[] = {
    "happy", "joyful", "merry", "glad", "elated",
    "delighted", "ecstatic", "euphoric", "jubilant", "rapturous"
};

// A function to analyze the sentiment of a given string
int analyze_sentiment(char *str) {
    int score = 0;
    char *word;

    // Tokenize the string into words
    word = strtok(str, " ");
    while (word != NULL) {
        // Check if the word is in the cheerful lexicon
        for (int i = 0; i < sizeof(cheerful_words) / sizeof(cheerful_words[0]); i++) {
            if (strcmp(word, cheerful_words[i]) == 0) {
                score++;
            }
        }

        // Move to the next word
        word = strtok(NULL, " ");
    }

    // Return the sentiment score
    return score;
}

int main() {
    // Get the input string from the user
    char str[100];
    printf("Enter a sentence to analyze: ");
    scanf("%[^\n]%*c", str);

    // Analyze the sentiment of the string
    int score = analyze_sentiment(str);

    // Print the result
    if (score > 0) {
        printf("Yay! Your sentence is full of cheer! :)\n");
    } else {
        printf("Oops! Your sentence could use a little more cheer. :(\n");
    }

    return 0;
}