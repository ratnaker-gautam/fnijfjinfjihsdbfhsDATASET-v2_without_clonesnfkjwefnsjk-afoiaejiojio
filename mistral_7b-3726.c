//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <math.h>

// Pre-trained Naive Bayes classifier
#define NUM_CATEGORIES 2
float p[NUM_CATEGORIES][26] = {
    {0.07, 0.13, 0.06, 0.1, 0.1, 0.07, 0.04, 0.12, 0.1, 0.1, 0.08, 0.1, 0.12, 0.05, 0.08, 0.15, 0.05, 0.1, 0.1, 0.09, 0.1, 0.05, 0.05, 0.04, 0.1}, // Positive
    {0.93, 0.87, 0.94, 0.9, 0.93, 0.94, 0.96, 0.88, 0.89, 0.91, 0.91, 0.95, 0.95, 0.91, 0.96, 0.95, 0.94, 0.92, 0.91, 0.92, 0.95, 0.95, 0.91, 0.95, 0.95} // Negative
};

// Pre-process text data
void preprocess(char *text, int *freq) {
    int length = strlen(text);
    for (int i = 0; i < length; i++) {
        if (isalpha(text[i])) {
            text[i] = tolower(text[i]);
            int index = text[i] - 'a';
            freq[index]++;
        }
    }
}

// Calculate log probabilities
void log_probabilities(int *freq, float *log_probs, int num_categories) {
    for (int i = 0; i < num_categories; i++) {
        for (int j = 0; j < 26; j++) {
            log_probs[i] += log(p[i][j] * pow(M_E, (double)freq[j]));
        }
    }
}

// Find the index of the maximum log probability
int argmax(float *log_probs, int num_categories) {
    float max_prob = log_probs[0];
    int max_index = 0;
    for (int i = 1; i < num_categories; i++) {
        if (log_probs[i] > max_prob) {
            max_prob = log_probs[i];
            max_index = i;
        }
    }
    return max_index;
}

// Analyze sentiment of given text
int analyze_sentiment(char *text) {
    int freq[26] = {0};
    preprocess(text, freq);
    float log_probs[NUM_CATEGORIES] = {0};
    log_probabilities(freq, log_probs, NUM_CATEGORIES);
    int sentiment = argmax(log_probs, NUM_CATEGORIES);
    return sentiment;
}

int main() {
    char text[100] = "I am so happy today! The sun is shining and the birds are singing.";
    int sentiment = analyze_sentiment(text);
    printf("Sentiment Analysis Result: ");
    if (sentiment == 0) {
        printf("Negative\n");
    } else {
        printf("Positive\n");
    }
    return 0;
}