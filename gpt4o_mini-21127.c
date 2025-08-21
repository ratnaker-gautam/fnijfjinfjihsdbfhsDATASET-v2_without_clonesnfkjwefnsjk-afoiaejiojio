//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_TEXT_LENGTH 1000
#define POSITIVE_WORDS 10
#define NEGATIVE_WORDS 10

char *positive_words[POSITIVE_WORDS] = {
    "happy", "joy", "great", "wonderful", "excellent",
    "love", "fantastic", "amazing", "positive", "superb"
};

char *negative_words[NEGATIVE_WORDS] = {
    "sad", "bad", "terrible", "horrible", "awful",
    "hate", "poor", "negative", "dreadful", "disappointing"
};

void convert_to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int count_sentiment_words(char *text, char **word_list, int list_size) {
    int count = 0;
    char *token = strtok(text, " ,.-\n");
    
    while (token != NULL) {
        convert_to_lowercase(token);
        for (int i = 0; i < list_size; i++) {
            if (strcmp(token, word_list[i]) == 0) {
                count++;
            }
        }
        token = strtok(NULL, " ,.-\n");
    }
    return count;
}

void analyze_sentiment(char *text) {
    int positive_count = count_sentiment_words(text, positive_words, POSITIVE_WORDS);
    int negative_count = count_sentiment_words(text, negative_words, NEGATIVE_WORDS);
    
    printf("Positive words count: %d\n", positive_count);
    printf("Negative words count: %d\n", negative_count);
    
    if (positive_count > negative_count) {
        printf("Overall Sentiment: Positive!\n");
    } else if (negative_count > positive_count) {
        printf("Overall Sentiment: Negative!\n");
    } else {
        printf("Overall Sentiment: Neutral!\n");
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];

    printf("Enter text (max 1000 characters): \n");
    if (fgets(text, sizeof(text), stdin) == NULL) {
        printf("Error reading input.\n");
        return 1;
    }

    // Analyze the sentiment of the provided text
    analyze_sentiment(text);
    
    return 0;
}