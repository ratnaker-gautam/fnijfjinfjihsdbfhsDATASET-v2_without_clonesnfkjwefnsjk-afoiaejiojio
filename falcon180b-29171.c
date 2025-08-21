//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 10
#define SENTIMENT_THRESHOLD 0.5

// Function to read a sentence from user input
void read_sentence(char sentence[MAX_SENTENCE_LENGTH]) {
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    sentence[strcspn(sentence, "\n")] = '\0';
}

// Function to tokenize a sentence into words
int tokenize_sentence(char sentence[MAX_SENTENCE_LENGTH], char words[MAX_WORD_LENGTH][MAX_WORD_LENGTH]) {
    int num_words = 0;
    char *token;

    // Tokenize the sentence into words
    token = strtok(sentence, " ");
    while (token!= NULL) {
        strcpy(words[num_words], token);
        num_words++;
        token = strtok(NULL, " ");
    }

    return num_words;
}

// Function to calculate the sentiment of a sentence
double calculate_sentiment(char words[MAX_WORD_LENGTH][MAX_WORD_LENGTH], int num_words) {
    double sentiment = 0.0;

    // Iterate over each word in the sentence
    for (int i = 0; i < num_words; i++) {
        char *word = words[i];

        // Check if the word is positive or negative
        if (strcmp(word, "happy") == 0 || strcmp(word, "joyful") == 0) {
            sentiment += 1.0;
        } else if (strcmp(word, "sad") == 0 || strcmp(word, "angry") == 0) {
            sentiment -= 1.0;
        }
    }

    // Normalize the sentiment score
    sentiment /= num_words;

    return sentiment;
}

// Function to print the sentiment analysis result
void print_sentiment_analysis(double sentiment) {
    if (sentiment >= SENTIMENT_THRESHOLD) {
        printf("The sentence is positive.\n");
    } else if (sentiment <= -SENTIMENT_THRESHOLD) {
        printf("The sentence is negative.\n");
    } else {
        printf("The sentence is neutral.\n");
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char words[MAX_WORD_LENGTH][MAX_WORD_LENGTH];

    read_sentence(sentence);
    int num_words = tokenize_sentence(sentence, words);
    double sentiment = calculate_sentiment(words, num_words);
    print_sentiment_analysis(sentiment);

    return 0;
}