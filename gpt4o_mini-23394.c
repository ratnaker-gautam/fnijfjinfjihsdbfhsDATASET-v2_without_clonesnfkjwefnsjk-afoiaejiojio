//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT 1000
#define MAX_WORD_LENGTH 50
#define MAX_POSITIVE_WORDS 10
#define MAX_NEGATIVE_WORDS 10

const char *positive_words[MAX_POSITIVE_WORDS] = {
    "happy", "joy", "wonderful", "excellent", "great", 
    "fantastic", "love", "amazing", "fantasy", "surprise"
};

const char *negative_words[MAX_NEGATIVE_WORDS] = {
    "sad", "bad", "terrible", "horrible", "hate", 
    "awful", "disappointing", "miserable", "shocking", "fear"
};

int is_positive(const char *word) {
    for (int i = 0; i < MAX_POSITIVE_WORDS; i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1; // positive word found
        }
    }
    return 0; // no positive word
}

int is_negative(const char *word) {
    for (int i = 0; i < MAX_NEGATIVE_WORDS; i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return 1; // negative word found
        }
    }
    return 0; // no negative word
}

void analyze_sentiment(const char *text) {
    char *token;
    int positive_count = 0;
    int negative_count = 0;

    char *text_copy = malloc(strlen(text) + 1);
    if (!text_copy) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(1);
    }
    
    strcpy(text_copy, text);

    token = strtok(text_copy, " ,.-!?;:");
    printf("Analyzing text: \"%s\"\n", text);
    while (token != NULL) {
        if (is_positive(token)) {
            positive_count++;
        } else if (is_negative(token)) {
            negative_count++;
        }
        token = strtok(NULL, " ,.-!?;:");
    }

    printf("Positive words: %d\n", positive_count);
    printf("Negative words: %d\n", negative_count);

    if (positive_count > negative_count) {
        printf("The sentiment is overall positive! 😃\n");
    } else if (negative_count > positive_count) {
        printf("The sentiment is overall negative! 😢\n");
    } else {
        printf("The sentiment is neutral! 😐\n");
    }

    free(text_copy);
}

int main() {
    char text[MAX_TEXT];

    printf("Welcome to the Sentiment Analysis Tool! 🎉\n");
    printf("Please enter the text to be analyzed (max %d characters):\n", MAX_TEXT - 1);
    
    if (fgets(text, MAX_TEXT, stdin)) {
        text[strcspn(text, "\n")] = 0; // Remove trailing newline
        analyze_sentiment(text);
    } else {
        fprintf(stderr, "An error occurred while reading input.\n");
    }

    return 0;
}