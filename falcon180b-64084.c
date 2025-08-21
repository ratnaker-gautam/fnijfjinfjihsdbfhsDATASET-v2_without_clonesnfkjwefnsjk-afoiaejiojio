//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define NUM_SENTIMENTS 3

// Function to remove punctuation from a sentence
void remove_punctuation(char* sentence) {
    int i, j;
    for (i = 0, j = 0; sentence[i]!= '\0'; i++) {
        if (!isspace(sentence[i]) &&!ispunct(sentence[i])) {
            sentence[j++] = tolower(sentence[i]);
        }
    }
    sentence[j] = '\0';
}

// Function to tokenize a sentence into words
void tokenize(char* sentence, char words[MAX_SENTENCE_LENGTH][MAX_WORD_LENGTH]) {
    int i, j;
    char delim[] = ",.?!;:";
    for (i = 0, j = 0; sentence[i]!= '\0'; i++) {
        if (strchr(delim, sentence[i])!= NULL) {
            words[j][i] = '\0';
            j++;
            i++;
        } else {
            strncat(words[j], &sentence[i], 1);
        }
    }
    words[j][i] = '\0';
}

// Function to perform sentiment analysis on a sentence
int analyze_sentiment(char* sentence) {
    int i, j, score = 0;
    char words[MAX_SENTENCE_LENGTH][MAX_WORD_LENGTH];
    tokenize(sentence, words);
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        for (j = 0; j < strlen(words[i]); j++) {
            if (isalpha(words[i][j])) {
                if (words[i][j] == 'a' || words[i][j] == 'e' || words[i][j] == 'i' || words[i][j] == 'o' || words[i][j] == 'u') {
                    score++;
                }
            }
        }
    }
    return score;
}

// Function to print the sentiment analysis result
void print_result(int score) {
    if (score <= 2) {
        printf("The sentence is negative.\n");
    } else if (score <= 4) {
        printf("The sentence is neutral.\n");
    } else {
        printf("The sentence is positive.\n");
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence to analyze:\n");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    remove_punctuation(sentence);
    int score = analyze_sentiment(sentence);
    print_result(score);
    return 0;
}