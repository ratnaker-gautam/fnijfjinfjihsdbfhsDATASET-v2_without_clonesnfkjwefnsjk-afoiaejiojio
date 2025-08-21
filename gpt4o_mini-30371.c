//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_KEYWORD_LENGTH 100
#define MAX_KEYWORDS 10

typedef struct {
    char keyword[MAX_KEYWORD_LENGTH];
    int weight;
} SentimentKeyword;

SentimentKeyword keyword_list[MAX_KEYWORDS] = {
    {"happy", 2},
    {"love", 3},
    {"good", 1},
    {"sad", -2},
    {"hate", -3},
    {"bad", -1},
    {"exciting", 2},
    {"terrible", -2},
    {"wonderful", 3},
    {"disappointing", -3}
};

int keyword_count = 10;

void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int analyze_sentiment(const char *text) {
    int total_sentiment = 0;

    char *token;
    char text_copy[MAX_TEXT_LENGTH];
    strncpy(text_copy, text, MAX_TEXT_LENGTH);
    text_copy[MAX_TEXT_LENGTH - 1] = '\0'; // Safety length
    
    token = strtok(text_copy, " ,.!?\"\n");

    while (token != NULL) {
        to_lower(token);
        for (int i = 0; i < keyword_count; i++) {
            if (strcmp(token, keyword_list[i].keyword) == 0) {
                total_sentiment += keyword_list[i].weight;
            }
        }
        token = strtok(NULL, " ,.!?\"\n");
    }
    
    return total_sentiment;
}

void explain_sentiment(int sentiment) {
    if (sentiment > 0) {
        printf("Your text is as cheerful as a puppy doing yoga!\n");
    } else if (sentiment < 0) {
        printf("Your text is as sad as a cat stuck in a tree!\n");
    } else {
        printf("Your text is as neutral as a perfectly cooked boiled potato.\n");
    }
}

int main() {
    char input_text[MAX_TEXT_LENGTH];

    printf("Welcome to the Super Duper Sentiment Analysis Tool!\n");
    printf("Type a little something, and I'll tell you how it makes me feel.\n");
    printf("Type 'exit' to stop me from processing your words of wisdom.\n");

    while (1) {
        printf("Enter your text (max %d chars): ", MAX_TEXT_LENGTH - 1);
        fgets(input_text, MAX_TEXT_LENGTH, stdin);
        
        // Remove newline character
        size_t len = strlen(input_text);
        if (len > 0 && input_text[len - 1] == '\n') {
            input_text[len - 1] = '\0';
        }

        if (strcmp(input_text, "exit") == 0) {
            printf("Goodbye! May your texts always be happy!\n");
            break;
        }

        int sentiment_score = analyze_sentiment(input_text);
        printf("Sentiment Score: %d\n", sentiment_score);
        explain_sentiment(sentiment_score);
    }

    return 0;
}