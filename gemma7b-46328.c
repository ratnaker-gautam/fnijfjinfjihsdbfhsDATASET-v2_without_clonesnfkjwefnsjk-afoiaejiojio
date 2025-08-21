//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 512

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    int sentiment_score = 0;
    int word_count = 0;

    // Get the sentence from the user
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Remove punctuation from the sentence
    char *sentence_without_punctuation = strpbrk(sentence, ".!?,");

    // Calculate the word count in the sentence
    word_count = count_words(sentence);

    // Calculate the sentiment score of the sentence
    sentiment_score = calculate_sentiment_score(sentence_without_punctuation);

    // Print the sentiment score
    printf("The sentiment score of the sentence is: %d\n", sentiment_score);

    return 0;
}

int count_words(char *sentence) {
    int word_count = 0;
    char *word = strtok(sentence, " ");

    while (word) {
        word_count++;
        word = strtok(NULL, " ");
    }

    return word_count;
}

int calculate_sentiment_score(char *sentence) {
    int sentiment_score = 0;
    char *word = strtok(sentence, " ");

    while (word) {
        int sentiment_value = get_sentiment_value(word);
        sentiment_score += sentiment_value;
        word = strtok(NULL, " ");
    }

    return sentiment_score;
}

int get_sentiment_value(char *word) {
    int sentiment_value = 0;

    if (strcmp(word, "happy") == 0) {
        sentiment_value = 3;
    } else if (strcmp(word, "sad") == 0) {
        sentiment_value = -3;
    } else if (strcmp(word, "good") == 0) {
        sentiment_value = 2;
    } else if (strcmp(word, "bad") == 0) {
        sentiment_value = -2;
    } else if (strcmp(word, "excellent") == 0) {
        sentiment_value = 5;
    } else if (strcmp(word, "terrible") == 0) {
        sentiment_value = -5;
    }

    return sentiment_value;
}