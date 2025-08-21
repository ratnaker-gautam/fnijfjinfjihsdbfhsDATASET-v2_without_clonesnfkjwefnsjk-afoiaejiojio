//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *sentiment;
    int count;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {{"positive", 0}, {"negative", 0}, {"neutral", 0}, {"happy", 0}, {"sad", 0}, {"angry", 0}};

void analyze_sentence(char *sentence) {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strstr(sentence, sentiments[i].sentiment)) {
            sentiments[i].count++;
        }
    }
}

void analyze_text(char *text) {
    char *sentence;
    int sentence_length;
    char *token;

    sentence = strtok(text, ".");
    while (sentence!= NULL) {
        sentence_length = strlen(sentence);
        if (sentence_length > MAX_SENTENCE_LENGTH) {
            printf("Sentence too long: %s\n", sentence);
        } else {
            analyze_sentence(sentence);
        }
        sentence = strtok(NULL, ".");
    }
}

void print_results() {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        printf("%s: %d\n", sentiments[i].sentiment, sentiments[i].count);
    }
}

int main() {
    char text[10000];

    printf("Enter text to analyze:\n");
    fgets(text, 10000, stdin);

    analyze_text(text);

    print_results();

    return 0;
}