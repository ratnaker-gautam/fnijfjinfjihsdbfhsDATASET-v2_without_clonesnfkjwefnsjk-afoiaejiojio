//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 20
#define MAX_SENTIMENT_WORDS 100
#define POSITIVE_SCORE 1
#define NEGATIVE_SCORE -1
#define NEUTRAL_SCORE 0

// Function to split a sentence into words
void split_sentence(char *sentence, char words[MAX_SENTENCE_LENGTH][MAX_WORD_LENGTH]) {
    int i = 0;
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        strcpy(words[i], token);
        i++;
        if (i >= MAX_SENTENCE_LENGTH) {
            break;
        }
        token = strtok(NULL, " ");
    }
}

// Function to calculate the sentiment score of a sentence
int calculate_sentiment_score(char words[MAX_SENTENCE_LENGTH][MAX_WORD_LENGTH]) {
    int score = 0;
    int positive_words = 0;
    int negative_words = 0;

    // Check each word in the sentence
    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        if (strlen(words[i]) > 0) {
            // Convert the word to lowercase
            for (int j = 0; j < strlen(words[i]); j++) {
                words[i][j] = tolower(words[i][j]);
            }

            // Check if the word is positive or negative
            if (strcmp(words[i], "happy") == 0 || strcmp(words[i], "joyful") == 0) {
                score += POSITIVE_SCORE;
                positive_words++;
            } else if (strcmp(words[i], "sad") == 0 || strcmp(words[i], "unhappy") == 0) {
                score -= NEGATIVE_SCORE;
                negative_words++;
            }
        }
    }

    // Calculate the final sentiment score
    if (positive_words > negative_words) {
        return POSITIVE_SCORE;
    } else if (negative_words > positive_words) {
        return NEGATIVE_SCORE;
    } else {
        return NEUTRAL_SCORE;
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char words[MAX_SENTENCE_LENGTH][MAX_WORD_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Remove the newline character from the end of the sentence
    sentence[strcspn(sentence, "\n")] = '\0';

    // Split the sentence into words
    split_sentence(sentence, words);

    // Calculate the sentiment score
    int score = calculate_sentiment_score(words);

    // Print the sentiment score
    if (score == POSITIVE_SCORE) {
        printf("The sentence is positive.\n");
    } else if (score == NEGATIVE_SCORE) {
        printf("The sentence is negative.\n");
    } else {
        printf("The sentence is neutral.\n");
    }

    return 0;
}