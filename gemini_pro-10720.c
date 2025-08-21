//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

// Array of positive words
const char *positive_words[] = {
    "good", "great", "excellent", "awesome", "superb",
    "wonderful", "fantastic", "marvelous", "terrific", "splendid"
};

// Array of negative words
const char *negative_words[] = {
    "bad", "terrible", "horrible", "awful", "dreadful",
    "miserable", "wretched", "pathetic", "lousy", "crappy"
};

// Get the sentiment score of a word
int get_sentiment_score(const char *word) {
    // Check if the word is positive
    for (int i = 0; i < sizeof(positive_words) / sizeof(const char *); i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1;
        }
    }

    // Check if the word is negative
    for (int i = 0; i < sizeof(negative_words) / sizeof(const char *); i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return -1;
        }
    }

    // The word is not positive or negative
    return 0;
}

// Get the sentiment score of a sentence
int get_sentence_sentiment_score(const char *sentence) {
    // Tokenize the sentence
    char *words[MAX_WORDS];
    int num_words = 0;
    char *token = strtok(sentence, " ");
    while (token != NULL) {
        words[num_words++] = token;
        token = strtok(NULL, " ");
    }

    // Get the sentiment score of each word
    int sentiment_score = 0;
    for (int i = 0; i < num_words; i++) {
        sentiment_score += get_sentiment_score(words[i]);
    }

    // Return the sentiment score of the sentence
    return sentiment_score;
}

int main() {
    // Get the sentence from the user
    char sentence[1000];
    printf("Enter a sentence: ");
    fgets(sentence, 1000, stdin);

    // Get the sentiment score of the sentence
    int sentiment_score = get_sentence_sentiment_score(sentence);

    // Print the sentiment score
    if (sentiment_score > 0) {
        printf("The sentence is positive.\n");
    } else if (sentiment_score < 0) {
        printf("The sentence is negative.\n");
    } else {
        printf("The sentence is neutral.\n");
    }

    return 0;
}