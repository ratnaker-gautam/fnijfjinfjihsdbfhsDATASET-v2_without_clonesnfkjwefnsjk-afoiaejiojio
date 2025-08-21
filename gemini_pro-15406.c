//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

// Define our known sentiment words and their associated values
typedef struct {
    char *word;  // this is the word
    int value;  // this is the sentiment in this word
} sentiment_t;

// We create a list of common sentiment words, with associated values
sentiment_t sentiment_words[] = {
    { "bad", -1 },
    { "terrible", -2 },
    { "awful", -3 },
    { "good", 1 },
    { "great", 2 },
    { "excellent", 3 },
};
#define NUM_SENTIMENT_WORDS (sizeof(sentiment_words) / sizeof(sentiment_words[0]))

// This function analyzes a given text and returns a sentiment score
int analyze_sentiment(char *text) {
    int sentiment = 0;  // start with a neutral sentiment
    int i;

    // Split the text into individual words
    char *words[100];  // assume no more than 100 words in the text
    int num_words = split_words(text, words, 100);

    // Loop through each word and add its sentiment value to the total sentiment
    for (i = 0; i < num_words; i++) {
        int j;
        for (j = 0; j < NUM_SENTIMENT_WORDS; j++) {
            if (!strcmp(words[i], sentiment_words[j].word)) {
                sentiment += sentiment_words[j].value;
                break;  // Exit the inner loop when a match is found
            }
        }
    }

    return sentiment;
}

int main() {
    char text[] = "This movie was really bad! It was the worst movie I've ever seen.";
    int sentiment = analyze_sentiment(text);
    printf("The sentiment of the text is: %d\n", sentiment);
    return 0;
}

// This function simply splits a string into individual words and stores them in an array
int split_words(char *text, char *words[], int max_words) {
    int num_words = 0;
    char *word = strtok(text, " ");

    while (word != NULL && num_words < max_words) {
        words[num_words++] = word;
        word = strtok(NULL, " ");
    }

    return num_words;
}