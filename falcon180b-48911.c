//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 1000

// Function to remove punctuation from a string
void remove_punctuation(char* sentence) {
    int i = 0;
    int j = 0;
    while (sentence[i]!= '\0') {
        if (!ispunct(sentence[i])) {
            sentence[j++] = sentence[i];
        }
        i++;
    }
    sentence[j] = '\0';
}

// Function to split a sentence into words
void split_sentence(char* sentence, char** words, int* word_count) {
    char* token = strtok(sentence, " ");
    int count = 0;
    while (token!= NULL) {
        if (count >= MAX_WORD_COUNT) {
            break;
        }
        words[count] = token;
        count++;
        token = strtok(NULL, " ");
    }
    *word_count = count;
}

// Function to calculate the sentiment score of a sentence
int calculate_sentiment_score(char** words, int word_count) {
    int score = 0;
    for (int i = 0; i < word_count; i++) {
        char* word = words[i];
        if (strcasecmp(word, "happy") == 0 || strcasecmp(word, "joy") == 0) {
            score += 1;
        } else if (strcasecmp(word, "sad") == 0 || strcasecmp(word, "anger") == 0) {
            score -= 1;
        }
    }
    return score;
}

// Function to print the sentiment analysis result
void print_sentiment_analysis(char* sentence, int score) {
    if (score > 0) {
        printf("The sentence is positive.\n");
    } else if (score < 0) {
        printf("The sentence is negative.\n");
    } else {
        printf("The sentence is neutral.\n");
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char* words[MAX_WORD_COUNT];
    int word_count;

    // Prompt the user to enter a sentence
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Remove punctuation from the sentence
    remove_punctuation(sentence);

    // Split the sentence into words
    split_sentence(sentence, words, &word_count);

    // Calculate the sentiment score of the sentence
    int score = calculate_sentiment_score(words, word_count);

    // Print the sentiment analysis result
    print_sentiment_analysis(sentence, score);

    return 0;
}