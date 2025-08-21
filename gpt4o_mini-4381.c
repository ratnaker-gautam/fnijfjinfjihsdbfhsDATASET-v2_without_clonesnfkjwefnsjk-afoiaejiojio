//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_TEXT_LENGTH 1000

const char *positive_words[] = {
    "happy", "joy", "love", "excellent", "great", "fantastic",
    "amazing", "wonderful", "positive", "success", "celebrate", "cheerful"
};

const char *negative_words[] = {
    "sad", "hate", "terrible", "bad", "awful", "horrible",
    "negative", "disappointing", "failure", "anger", "frustration", "sorrow"
};

int is_positive(const char *word) {
    for (int i = 0; i < sizeof(positive_words) / sizeof(positive_words[0]); i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_negative(const char *word) {
    for (int i = 0; i < sizeof(negative_words) / sizeof(negative_words[0]); i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void analyze_sentiment(const char *text) {
    char *copy_of_text = strdup(text);
    char *word = strtok(copy_of_text, " ,.!?;:\n");
    int positive_count = 0;
    int negative_count = 0;

    while (word != NULL) {
        // Normalize word to lowercase
        for (int i = 0; word[i]; i++) {
            word[i] = tolower(word[i]);
        }

        if (is_positive(word)) {
            positive_count++;
        } else if (is_negative(word)) {
            negative_count++;
        }

        word = strtok(NULL, " ,.!?;:\n");
    }

    free(copy_of_text);
    
    printf("Positive Words: %d\n", positive_count);
    printf("Negative Words: %d\n", negative_count);

    if (positive_count > negative_count) {
        printf("Sentiment: Positive\n");
    } else if (negative_count > positive_count) {
        printf("Sentiment: Negative\n");
    } else {
        printf("Sentiment: Neutral\n");
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];

    printf("Welcome to the Simple Sentiment Analysis Tool!\n");
    printf("Please enter your text (end with CTRL+D in a new line):\n");

    // Read input text until EOF
    size_t length = 0;
    int read;

    while ((read = getline(&text, &length, stdin)) != -1) {
        analyze_sentiment(text);
        printf("\nPlease enter your text (end with CTRL+D in a new line):\n");
    }

    return 0;
}