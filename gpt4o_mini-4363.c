//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 200

// Structure to hold the positive and negative words
typedef struct {
    char positive[MAX_WORDS][MAX_WORD_LENGTH];
    char negative[MAX_WORDS][MAX_WORD_LENGTH];
    int pos_count;
    int neg_count;
} SentimentDictionary;

// Function to initialize the sentiment dictionary
void init_sentiment_dictionary(SentimentDictionary *dict) {
    dict->pos_count = 0;
    dict->neg_count = 0;
    
    // Sample positive words
    strcpy(dict->positive[dict->pos_count++], "happy");
    strcpy(dict->positive[dict->pos_count++], "joy");
    strcpy(dict->positive[dict->pos_count++], "excited");
    strcpy(dict->positive[dict->pos_count++], "excellent");
    strcpy(dict->positive[dict->pos_count++], "good");
    
    // Sample negative words
    strcpy(dict->negative[dict->neg_count++], "sad");
    strcpy(dict->negative[dict->neg_count++], "angry");
    strcpy(dict->negative[dict->neg_count++], "bad");
    strcpy(dict->negative[dict->neg_count++], "terrible");
    strcpy(dict->negative[dict->neg_count++], "displeased");
}

// Function to analyze sentiment
int analyze_sentiment(const char *text, SentimentDictionary *dict) {
    char *word;
    int score = 0;

    // Tokenizing the input text by spaces
    char *text_copy = strdup(text);
    word = strtok(text_copy, " ");

    while (word != NULL) {
        // Check if the word is in positive words
        for (int i = 0; i < dict->pos_count; i++) {
            if (strcasecmp(word, dict->positive[i]) == 0) {
                score++;
                break;
            }
        }
        
        // Check if the word is in negative words
        for (int i = 0; i < dict->neg_count; i++) {
            if (strcasecmp(word, dict->negative[i]) == 0) {
                score--;
                break;
            }
        }

        word = strtok(NULL, " "); // Get the next word
    }

    free(text_copy); // Free the duplicated string
    return score;
}

// Function to interpret the sentiment score
void interpret_sentiment(int score) {
    if (score > 0) {
        printf("Overall sentiment: Positive (score: %d)\n", score);
    } else if (score < 0) {
        printf("Overall sentiment: Negative (score: %d)\n", score);
    } else {
        printf("Overall sentiment: Neutral (score: %d)\n", score);
    }
}

// Main function
int main() {
    SentimentDictionary dict;
    init_sentiment_dictionary(&dict);

    char input_text[MAX_TEXT_LENGTH];

    printf("Enter a sentence to analyze its sentiment:\n");
    fgets(input_text, sizeof(input_text), stdin);
    
    // Remove newline character at the end
    input_text[strcspn(input_text, "\n")] = 0;

    int sentiment_score = analyze_sentiment(input_text, &dict);
    interpret_sentiment(sentiment_score);

    return 0;
}