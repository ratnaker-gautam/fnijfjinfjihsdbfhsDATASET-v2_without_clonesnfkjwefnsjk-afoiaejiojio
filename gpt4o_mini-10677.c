//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_LENGTH 256
#define MAX_WORDS 50

typedef struct {
    char sentence[MAX_LENGTH];
    int sentiment_score;
} Sentence;

const char *positive_words[] = {"good", "happy", "joy", "love", "excellent", "great", "fantastic", NULL};
const char *negative_words[] = {"bad", "sad", "hate", "terrible", "awful", "horrible", NULL};

int analyze_sentiment(char *sentence) {
    int score = 0;
    char *word = strtok(sentence, " ");
    
    while (word != NULL) {
        for (int i = 0; positive_words[i] != NULL; i++) {
            if (strcasecmp(word, positive_words[i]) == 0) {
                score++;
                break;
            }
        }
        for (int i = 0; negative_words[i] != NULL; i++) {
            if (strcasecmp(word, negative_words[i]) == 0) {
                score--;
                break;
            }
        }
        word = strtok(NULL, " ");
    }
    
    return score;
}

void load_sentences(Sentence *sentences, int *count) {
    printf("Enter up to %d sentences (type 'STOP' to finish):\n", MAX_SENTENCES);
    for (int i = 0; i < MAX_SENTENCES; i++) {
        fgets(sentences[i].sentence, MAX_LENGTH, stdin);
        sentences[i].sentence[strcspn(sentences[i].sentence, "\n")] = 0; // Remove newline character
        if (strcasecmp(sentences[i].sentence, "STOP") == 0) {
            break;
        }
        sentences[i].sentiment_score = analyze_sentiment(sentences[i].sentence);
        (*count)++;
    }
}

void display_results(Sentence *sentences, int count) {
    printf("\nSentiment Analysis Results:\n");
    for (int i = 0; i < count; i++) {
        printf("\"%s\" -> Sentiment Score: %d\n", sentences[i].sentence, sentences[i].sentiment_score);
    }
}

int main() {
    Sentence sentences[MAX_SENTENCES];
    int count = 0;

    load_sentences(sentences, &count);
    display_results(sentences, count);

    return 0;
}