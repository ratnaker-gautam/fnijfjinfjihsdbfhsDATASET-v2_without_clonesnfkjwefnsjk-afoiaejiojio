//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 4

typedef struct {
    char *sentiment;
    int count;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"Happy", 0},
    {"Sad", 0},
    {"Angry", 0},
    {"Neutral", 0}
};

void analyze_sentence(char *sentence) {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strstr(sentence, sentiments[i].sentiment)!= NULL) {
            sentiments[i].count++;
            break;
        }
    }
}

void print_results() {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        printf("%s: %d\n", sentiments[i].sentiment, sentiments[i].count);
    }
}

int main() {
    char input_buffer[MAX_SENTENCE_LENGTH];
    char *sentence;
    int sentence_length;
    int i;

    printf("Welcome to the Retro Sentiment Analysis Tool!\n");
    printf("Enter some text to analyze: ");

    fgets(input_buffer, MAX_SENTENCE_LENGTH, stdin);
    input_buffer[strcspn(input_buffer, "\n")] = '\0';

    sentence = strtok(input_buffer, " ");
    while (sentence!= NULL) {
        sentence_length = strlen(sentence);
        if (sentence_length > MAX_SENTENCE_LENGTH) {
            printf("Error: Sentence too long!\n");
            exit(1);
        }
        analyze_sentence(sentence);
        sentence = strtok(NULL, " ");
    }

    print_results();

    return 0;
}