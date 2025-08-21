//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_NUM_SENTENCES 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int sentiment_score;
} Sentence;

Sentence sentences[MAX_NUM_SENTENCES];
char* sentiments[NUM_SENTIMENTS] = {"Positive", "Negative", "Neutral", "Happy", "Sad", "Angry"};

int num_sentences = 0;

void add_sentence(char* sentence) {
    if (num_sentences >= MAX_NUM_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }

    int length = strlen(sentence);
    if (length > MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence is too long.\n");
        return;
    }

    strcpy(sentences[num_sentences].sentence, sentence);
    sentences[num_sentences].sentiment_score = 0;
    num_sentences++;
}

int analyze_sentiment(char* sentence) {
    int length = strlen(sentence);
    int score = 0;

    for (int i = 0; i < length; i++) {
        if (isalpha(sentence[i])) {
            if (isupper(sentence[i])) {
                score += 1;
            } else {
                score -= 1;
            }
        }
    }

    return score;
}

void print_analysis() {
    int total_score = 0;

    printf("Sentence\tSentiment\n");
    for (int i = 0; i < num_sentences; i++) {
        total_score += sentences[i].sentiment_score;
        printf("%s\t%s\n", sentences[i].sentence, sentiments[sentences[i].sentiment_score]);
    }

    double average_score = (double)total_score / num_sentences;
    printf("\nAverage sentiment score: %.2f\n", average_score);
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter sentences to analyze (type 'done' when finished):\n");

    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        if (strcmp(sentence, "done") == 0) {
            break;
        }

        add_sentence(sentence);
    }

    print_analysis();

    return 0;
}