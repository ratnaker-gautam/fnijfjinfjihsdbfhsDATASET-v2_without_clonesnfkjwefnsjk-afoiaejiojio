//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 100
#define MAX_INPUT_LENGTH 1000

// Function to remove trailing newline character from a string
void trim_newline(char *str) {
    char *pos;
    if ((pos = strchr(str, '\n')) != NULL) {
        *pos = '\0';
    }
}

// Function to tokenize input string into words
int tokenize(char *input, char words[MAX_WORDS][MAX_WORD_LENGTH]) {
    int word_count = 0;
    char *token = strtok(input, " ");
    
    while (token != NULL && word_count < MAX_WORDS) {
        strncpy(words[word_count], token, MAX_WORD_LENGTH - 1);
        words[word_count][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null termination
        word_count++;
        token = strtok(NULL, " ");
    }
    return word_count;
}

// Function to perform sentiment analysis based on positive and negative words
int analyze_sentiment(char words[MAX_WORDS][MAX_WORD_LENGTH], int word_count) {
    const char *positive_words[] = {"good", "happy", "excellent", "great", "love"};
    const char *negative_words[] = {"bad", "sad", "terrible", "hate", "awful"};
    int sentiment_score = 0;

    for (int i = 0; i < word_count; i++) {
        for (int j = 0; j < sizeof(positive_words) / sizeof(positive_words[0]); j++) {
            if (strcasecmp(words[i], positive_words[j]) == 0) {
                sentiment_score++;
            }
        }
        for (int k = 0; k < sizeof(negative_words) / sizeof(negative_words[0]); k++) {
            if (strcasecmp(words[i], negative_words[k]) == 0) {
                sentiment_score--;
            }
        }
    }
    return sentiment_score;
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    
    printf("Enter a sentence for sentiment analysis:\n");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        trim_newline(input);
        
        int word_count = tokenize(input, words);
        int sentiment_score = analyze_sentiment(words, word_count);
        
        if (sentiment_score > 0) {
            printf("The sentiment is positive with a score of: %d\n", sentiment_score);
        } else if (sentiment_score < 0) {
            printf("The sentiment is negative with a score of: %d\n", sentiment_score);
        } else {
            printf("The sentiment is neutral with a score of: 0\n");
        }
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS;
}