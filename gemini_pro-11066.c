//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the sentiment scores for each word
int sentiment_scores[] = {
    [0] = -1, // "bad"
    [1] = 1,  // "good"
    [2] = -2, // "terrible"
    [3] = 2,  // "excellent"
    [4] = -3, // "awful"
    [5] = 3,  // "amazing"
};

// Compute the sentiment score for a given sentence
int compute_sentiment_score(char *sentence) {
    // Tokenize the sentence into words
    char *words[100];
    int num_words = 0;
    char *word = strtok(sentence, " ");
    while (word != NULL) {
        words[num_words++] = word;
        word = strtok(NULL, " ");
    }

    // Compute the sentiment score for each word
    int sentiment_score = 0;
    for (int i = 0; i < num_words; i++) {
        int word_index = -1;
        for (int j = 0; j < sizeof(sentiment_scores) / sizeof(int); j++) {
            if (strcmp(words[i], words[j]) == 0) {
                word_index = j;
                break;
            }
        }
        if (word_index != -1) {
            sentiment_score += sentiment_scores[word_index];
        }
    }

    return sentiment_score;
}

// Print the sentiment score for a given sentence
void print_sentiment_score(char *sentence) {
    int sentiment_score = compute_sentiment_score(sentence);
    printf("The sentiment score for \"%s\" is %d\n", sentence, sentiment_score);
}

int main() {
    // Sample sentences
    char *sentences[] = {
        "This movie is bad.",
        "This movie is good.",
        "This movie is terrible.",
        "This movie is excellent.",
        "This movie is awful.",
        "This movie is amazing.",
    };

    // Print the sentiment score for each sample sentence
    for (int i = 0; i < sizeof(sentences) / sizeof(char *); i++) {
        print_sentiment_score(sentences[i]);
    }

    return 0;
}