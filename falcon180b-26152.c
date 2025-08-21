//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000

// Function to remove punctuations from a sentence
void remove_punctuations(char *sentence) {
    int i, j;
    for (i = 0, j = 0; sentence[i]!= '\0'; i++) {
        if (!isalnum(sentence[i])) {
            continue;
        }
        sentence[j++] = tolower(sentence[i]);
    }
    sentence[j] = '\0';
}

// Function to tokenize a sentence into words
int tokenize_sentence(char *sentence, char **tokens) {
    int num_tokens = 0;
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }
    return num_tokens;
}

// Function to calculate the sentiment score of a sentence
float calculate_sentiment_score(char *sentence) {
    int i;
    float sentiment_score = 0.0;
    char *tokens[MAX_SENTENCE_LENGTH];
    int num_tokens = tokenize_sentence(sentence, tokens);

    for (i = 0; i < num_tokens; i++) {
        if (strcmp(tokens[i], "happy") == 0 || strcmp(tokens[i], "joy") == 0) {
            sentiment_score += 1.0;
        } else if (strcmp(tokens[i], "sad") == 0 || strcmp(tokens[i], "anger") == 0) {
            sentiment_score -= 1.0;
        }
    }

    return sentiment_score;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);

    remove_punctuations(sentence);
    float sentiment_score = calculate_sentiment_score(sentence);

    if (sentiment_score > 0) {
        printf("The sentiment of the sentence is positive.\n");
    } else if (sentiment_score < 0) {
        printf("The sentiment of the sentence is negative.\n");
    } else {
        printf("The sentiment of the sentence is neutral.\n");
    }

    return 0;
}