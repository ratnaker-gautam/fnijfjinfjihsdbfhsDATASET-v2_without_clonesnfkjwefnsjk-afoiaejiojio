//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_WORD_LENGTH 20
#define MAX_MESSAGE_LENGTH 500
#define MAX_NUM_WORDS 1000

// Function to tokenize the input message
void tokenize(char *message, char **tokens) {
    int num_tokens = 0;
    char *token = strtok(message, " ");
    while (token!= NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }
}

// Function to calculate the frequency of each word in the message
void calculate_word_frequency(char **tokens, int num_tokens, int *word_frequency) {
    for (int i = 0; i < num_tokens; i++) {
        char *word = tokens[i];
        int word_length = strlen(word);
        if (word_length > MAX_WORD_LENGTH) {
            word_length = MAX_WORD_LENGTH;
        }
        word_frequency[i] = 1;
        for (int j = 1; j < word_length; j++) {
            if (isalpha(word[j])) {
                word_frequency[i]++;
            }
        }
    }
}

// Function to calculate the spam score of the message
int calculate_spam_score(int *word_frequency, int num_tokens) {
    int spam_score = 0;
    for (int i = 0; i < num_tokens; i++) {
        if (word_frequency[i] > 1) {
            spam_score += word_frequency[i] * word_frequency[i];
        }
    }
    return spam_score;
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    printf("Enter a message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0';

    char *tokens[MAX_NUM_WORDS];
    int num_tokens = 0;
    tokenize(message, tokens);

    int word_frequency[MAX_NUM_WORDS];
    calculate_word_frequency(tokens, num_tokens, word_frequency);

    int spam_score = calculate_spam_score(word_frequency, num_tokens);

    if (spam_score > 10) {
        printf("Message is spam.\n");
    } else {
        printf("Message is not spam.\n");
    }

    return 0;
}