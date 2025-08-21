//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

// Function to tokenize the input string
int tokenize(char* input, char** tokens) {
    int count = 0;
    char* token = strtok(input, " ");
    while (token!= NULL) {
        tokens[count++] = token;
        token = strtok(NULL, " ");
    }
    return count;
}

// Function to calculate the frequency of each token
void calculate_frequency(char** tokens, int num_tokens, int* frequencies) {
    for (int i = 0; i < num_tokens; i++) {
        frequencies[i] = 0;
    }
    for (int i = 0; i < num_tokens; i++) {
        for (int j = i + 1; j < num_tokens; j++) {
            if (strcmp(tokens[i], tokens[j]) == 0) {
                frequencies[i]++;
            }
        }
    }
}

// Function to calculate the score of each token
void calculate_score(int* frequencies, int num_tokens, double* scores) {
    for (int i = 0; i < num_tokens; i++) {
        scores[i] = (double) frequencies[i] / num_tokens;
    }
}

// Function to classify the input as spam or not spam
int classify(double* scores, int num_tokens) {
    double sum = 0;
    for (int i = 0; i < num_tokens; i++) {
        sum += scores[i];
    }
    if (sum > 0.5) {
        return 1; // Spam
    } else {
        return 0; // Not Spam
    }
}

int main() {
    char input[MAX_TOKEN_LENGTH];
    char* tokens[MAX_TOKENS];
    int num_tokens;
    int frequencies[MAX_TOKENS];
    double scores[MAX_TOKENS];

    printf("Enter the input string: ");
    fgets(input, MAX_TOKEN_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    num_tokens = tokenize(input, tokens);
    calculate_frequency(tokens, num_tokens, frequencies);
    calculate_score(frequencies, num_tokens, scores);

    int is_spam = classify(scores, num_tokens);

    if (is_spam) {
        printf("Input is classified as spam.\n");
    } else {
        printf("Input is not classified as spam.\n");
    }

    return 0;
}