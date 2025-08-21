//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_TEXT 1024
#define MAX_WORD_LENGTH 50
#define MAX_POSITIVE_WORDS 100
#define MAX_NEGATIVE_WORDS 100

// A poetic take on sentiment analysis
const char *positive_words[] = {
    "love", "happy", "joy", "wonderful", "great", "excellent", 
    "fantastic", "amazing", "beautiful", "positive", "delight", 
    "cheer", "good", "smile", "friend", "sweet", "hopeful", 
    "inspiring", "success", "courage", "blessing"
};

const char *negative_words[] = {
    "hate", "sad", "anger", "terrible", "bad", "poor", 
    "horrible", "awful", "disappointing", "negative", 
    "fear", "failure", "gloom", "miserable", "cry", "pain", 
    "sorrow", "suffer", "lost", "doubt", "anguish"
};

int is_positive(const char *word) {
    for (int i = 0; i < MAX_POSITIVE_WORDS; i++) {
        if (strcasecmp(word, positive_words[i]) == 0) {
            return 1; // found a positive word
        }
    }
    return 0; // not a positive word
}

int is_negative(const char *word) {
    for (int i = 0; i < MAX_NEGATIVE_WORDS; i++) {
        if (strcasecmp(word, negative_words[i]) == 0) {
            return 1; // found a negative word
        }
    }
    return 0; // not a negative word
}

void analyze_sentiment(const char *text) {
    char *token;
    char text_copy[MAX_TEXT];
    strcpy(text_copy, text);
    
    int positive_count = 0, negative_count = 0;
    
    token = strtok(text_copy, " .,!?\"'\n");
    while (token != NULL) {
        if (is_positive(token)) {
            positive_count++;
        }
        if (is_negative(token)) {
            negative_count++;
        }
        token = strtok(NULL, " .,!?\"'\n");
    }

    // Artistic output of the sentiments
    printf("In this tapestry of words:\n");
    printf("- Positive emotions: %d\n", positive_count);
    printf("- Negative emotions: %d\n", negative_count);
    
    if (positive_count > negative_count) {
        printf("The overall sentiment is POSITIVE, blooming like a flower in spring.\n");
    } else if (negative_count > positive_count) {
        printf("The overall sentiment is NEGATIVE, like shadows stretching at dusk.\n");
    } else {
        printf("The sentiment is NEUTRAL, a delicate balance, like day and night's embrace.\n");
    }
}

int main() {
    char input[MAX_TEXT];

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Please enter your text for analysis (max %d characters):\n", MAX_TEXT);
    fgets(input, MAX_TEXT, stdin);

    // Remove the newline character at the end
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    analyze_sentiment(input);
    
    return 0;
}