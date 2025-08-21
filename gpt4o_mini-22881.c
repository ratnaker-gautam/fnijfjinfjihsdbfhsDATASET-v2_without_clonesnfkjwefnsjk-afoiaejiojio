//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 200

// Simple sentiment word lists
char *positive_words[] = {
    "happy", "joy", "great", "fantastic", "love", "excellent", "wonderful", NULL
};

char *negative_words[] = {
    "sad", "bad", "terrible", "hate", "awful", "worst", "horrible", NULL
};

// Function to classify sentiment of the text
int analyze_sentiment(char *text) {
    int positive_count = 0;
    int negative_count = 0;
    
    char *word;
    char *text_copy = strdup(text); // Duplicate text for tokenization

    // Tokenize the text into words
    word = strtok(text_copy, " ");
    while (word != NULL) {
        // Check positive words
        for (int i = 0; positive_words[i] != NULL; i++) {
            if (strcasecmp(word, positive_words[i]) == 0) {
                positive_count++;
                break;
            }
        }
        // Check negative words
        for (int i = 0; negative_words[i] != NULL; i++) {
            if (strcasecmp(word, negative_words[i]) == 0) {
                negative_count++;
                break;
            }
        }
        word = strtok(NULL, " ");
    }
    
    free(text_copy); // Clean up memory
    
    if (positive_count > negative_count) {
        return 1; // Positive sentiment
    } else if (negative_count > positive_count) {
        return -1; // Negative sentiment
    } else {
        return 0; // Neutral sentiment
    }
}

// Function to display sentiment analysis result
void display_result(int sentiment) {
    if (sentiment > 0) {
        printf("The sentiment of the text is Positive.\n");
    } else if (sentiment < 0) {
        printf("The sentiment of the text is Negative.\n");
    } else {
        printf("The sentiment of the text is Neutral.\n");
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];

    printf("Enter a text for sentiment analysis (Max %d characters):\n", MAX_TEXT_LENGTH - 1);
    fgets(text, sizeof(text), stdin);

    // Remove trailing newline character
    text[strcspn(text, "\n")] = 0;

    int sentiment = analyze_sentiment(text);
    display_result(sentiment);

    return 0;
}