//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define DICTIONARY_SIZE 10
typedef struct {
    char word[20];
    int sentiment;
} Dictionary;

Dictionary dictionary[DICTIONARY_SIZE] = {
    {"happy", 1},
    {"sad", -1},
    {"good", 1},
    {"bad", -1},
    {"love", 1},
    {"hate", -1},
    {"excited", 1},
    {"boring", -1},
    {"amazing", 1},
    {"terrible", -1}
};

int analyze_sentiment(char *text) {
    int sentiment_sum = 0;
    char *token;
    char word[20];
    int i;

    token = strtok(text, " .,:;!?");
    while (token != NULL) {
        for (i = 0; i < DICTIONARY_SIZE; i++) {
            strcpy(word, dictionary[i].word);
            if (strcasecmp(token, word) == 0) {
                sentiment_sum += dictionary[i].sentiment;
                break;
            }
        }
        token = strtok(NULL, " .,:;!?");
    }

    return sentiment_sum;
}

int main() {
    char text[100];
    int sentiment;

    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    sentiment = analyze_sentiment(text);

    if (sentiment > 0) {
        printf("Positive sentiment\n");
    } else if (sentiment < 0) {
        printf("Negative sentiment\n");
    } else {
        printf("Neutral sentiment\n");
    }

    return 0;
}