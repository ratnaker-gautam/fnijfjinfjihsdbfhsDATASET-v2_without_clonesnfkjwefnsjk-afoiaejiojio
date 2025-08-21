//Falcon2-11B DATASET v1.0 Category: Sentiment analysis tool ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char *word;
    int sentiment;
} WordSentiment;

typedef struct {
    WordSentiment words[MAX_WORD_LENGTH];
    int num_words;
} SentimentDictionary;

void initialize_dictionary(SentimentDictionary *dict) {
    dict->num_words = 0;
    int i;
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        dict->words[i].word = (char *)malloc(sizeof(char) * MAX_LENGTH);
        dict->words[i].sentiment = 0;
    }
}

void add_word_to_dictionary(SentimentDictionary *dict, char *word, int sentiment) {
    int i;
    for (i = 0; i < dict->num_words; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            dict->words[i].sentiment = sentiment;
            return;
        }
    }
    dict->num_words++;
    dict->words[dict->num_words - 1].word = (char *)malloc(sizeof(char) * MAX_LENGTH);
    strcpy(dict->words[dict->num_words - 1].word, word);
    dict->words[dict->num_words - 1].sentiment = sentiment;
}

void print_dictionary(SentimentDictionary *dict) {
    int i;
    printf("Dictionary:\n");
    for (i = 0; i < dict->num_words; i++) {
        printf("Word: %s, Sentiment: %d\n", dict->words[i].word, dict->words[i].sentiment);
    }
}

int main() {
    SentimentDictionary dict;
    initialize_dictionary(&dict);

    // Add some words to the dictionary
    add_word_to_dictionary(&dict, "good", 1);
    add_word_to_dictionary(&dict, "bad", -1);
    add_word_to_dictionary(&dict, "great", 1);
    add_word_to_dictionary(&dict, "terrible", -1);
    add_word_to_dictionary(&dict, "horrible", -1);

    // Test sentiment analysis
    char *text = "This is a great day, but it is also terrible and horrible.";
    int sentiment = 0;
    char *word;
    int i = 0;
    while ((word = strtok(text, " "))!= NULL) {
        sentiment += dict.words[i].sentiment;
        i++;
    }
    printf("Sentiment: %d\n", sentiment);

    return 0;
}