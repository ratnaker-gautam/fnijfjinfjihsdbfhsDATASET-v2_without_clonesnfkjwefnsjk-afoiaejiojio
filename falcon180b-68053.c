//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LEN 100
#define MAX_WORD_LEN 20
#define NUM_SENTIMENTS 3

// Function to tokenize a sentence
void tokenize_sentence(char* sentence, char* tokens[], int num_tokens) {
    char* token = strtok(sentence, ",.?!");
    int i = 0;
    while (token!= NULL && i < num_tokens) {
        strcpy(tokens[i], token);
        i++;
        token = strtok(NULL, ",.?!");
    }
}

// Function to calculate the sentiment score of a sentence
int calculate_sentiment_score(char* sentence) {
    int score = 0;
    char* tokens[MAX_SENTENCE_LEN];
    int num_tokens = 0;
    tokenize_sentence(sentence, tokens, MAX_SENTENCE_LEN);
    for (int i = 0; i < num_tokens; i++) {
        int word_score = 0;
        char* word = strtok(tokens[i], ",.?!");
        while (word!= NULL) {
            if (strcmp(word, "happy") == 0) {
                word_score += 1;
            } else if (strcmp(word, "sad") == 0) {
                word_score -= 1;
            }
            word = strtok(NULL, ",.?!");
        }
        score += word_score;
    }
    return score;
}

// Function to print the sentiment analysis results
void print_sentiment_analysis(char* sentence, int sentiment_score) {
    if (sentiment_score > 0) {
        printf("The sentiment of the sentence is positive.\n");
    } else if (sentiment_score < 0) {
        printf("The sentiment of the sentence is negative.\n");
    } else {
        printf("The sentiment of the sentence is neutral.\n");
    }
}

// Recursive function to analyze the sentiment of a sentence
void analyze_sentiment_recursive(char* sentence, int depth) {
    int sentiment_score = calculate_sentiment_score(sentence);
    print_sentiment_analysis(sentence, sentiment_score);
    if (depth > 0) {
        analyze_sentiment_recursive(sentence, depth - 1);
    }
}

// Main function
int main() {
    char sentence[MAX_SENTENCE_LEN];
    printf("Enter a sentence to analyze its sentiment:\n");
    fgets(sentence, MAX_SENTENCE_LEN, stdin);
    analyze_sentiment_recursive(sentence, 3);
    return 0;
}