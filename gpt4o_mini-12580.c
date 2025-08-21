//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 100
#define MAX_SENTIMENTS 10
#define MAX_SENTIMENT_LENGTH 20

typedef struct {
    char word[MAX_SENTIMENT_LENGTH];
    int score;
} SentimentScore;

typedef struct {
    SentimentScore scores[MAX_SENTIMENTS];
    int count;
} SentimentDictionary;

void initialize_dictionary(SentimentDictionary *dict) {
    dict->count = 0;
    
    // Example sentiment words and scores
    strcpy(dict->scores[dict->count].word, "good");
    dict->scores[dict->count].score = 1;
    dict->count++;

    strcpy(dict->scores[dict->count].word, "happy");
    dict->scores[dict->count].score = 1;
    dict->count++;

    strcpy(dict->scores[dict->count].word, "great");
    dict->scores[dict->count].score = 1;
    dict->count++;

    strcpy(dict->scores[dict->count].word, "bad");
    dict->scores[dict->count].score = -1;
    dict->count++;

    strcpy(dict->scores[dict->count].word, "sad");
    dict->scores[dict->count].score = -1;
    dict->count++;

    strcpy(dict->scores[dict->count].word, "terrible");
    dict->scores[dict->count].score = -1;
    dict->count++;
}

int get_sentiment_score(SentimentDictionary *dict, const char *word) {
    for (int i = 0; i < dict->count; i++) {
        if (strcmp(dict->scores[i].word, word) == 0) {
            return dict->scores[i].score;
        }
    }
    return 0; // Neutral sentiment
}

void analyze_sentiment(const char *text, SentimentDictionary *dict) {
    char *words[MAX_WORDS];
    int score = 0;
    int word_count = 0;
    
    char *token = strtok(text, " ");
    while (token != NULL && word_count < MAX_WORDS) {
        words[word_count++] = token;
        token = strtok(NULL, " ");
    }

    for (int i = 0; i < word_count; i++) {
        score += get_sentiment_score(dict, words[i]);
    }

    if (score > 0) {
        printf("Overall Sentiment: Positive\n");
    } else if (score < 0) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

int main() {
    SentimentDictionary dict;
    initialize_dictionary(&dict);
    
    char text[MAX_LINE_LENGTH];

    printf("Enter text for sentiment analysis (type 'exit' to quit):\n");
    while (1) {
        printf("> ");
        fgets(text, MAX_LINE_LENGTH, stdin);

        // Remove newline character from input
        text[strcspn(text, "\n")] = 0;

        if (strcmp(text, "exit") == 0) {
            break;
        }

        analyze_sentiment(text, &dict);
    }

    return 0;
}