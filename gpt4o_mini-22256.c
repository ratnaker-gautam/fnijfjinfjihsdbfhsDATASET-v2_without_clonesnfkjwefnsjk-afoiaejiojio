//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_LEN 256

// Structure to hold a sentence and its sentiment score
typedef struct {
    char sentence[MAX_LEN];
    int score; // Positive = 1, Neutral = 0, Negative = -1
} SentimentAnalysis;

const char *positiveWords[] = {
    "good", "happy", "joy", "love", "excellent", "great", "fantastic", "amazing", "wonderful", "best"
};

const char *negativeWords[] = {
    "bad", "sad", "angry", "hate", "terrible", "awful", "horrible", "worst", "fail", "disappoint"
};

int isWordInList(const char *word, const char *list[], int listSize) {
    for (int i = 0; i < listSize; i++) {
        if (strcmp(word, list[i]) == 0) {
            return 1; // found
        }
    }
    return 0; // not found
}

// Analyzes the sentiment of a sentence
int analyzeSentiment(const char *sentence) {
    char *token;
    char *sentCopy = strdup(sentence);
    int score = 0;
    
    // Tokenize the sentence by whitespace to get individual words
    token = strtok(sentCopy, " ");
    while (token != NULL) {
        if (isWordInList(token, positiveWords, sizeof(positiveWords) / sizeof(positiveWords[0]))) {
            score++;
        } else if (isWordInList(token, negativeWords, sizeof(negativeWords) / sizeof(negativeWords[0]))) {
            score--;
        }
        token = strtok(NULL, " ");
    }
    
    free(sentCopy);
    return score;
}

// Get user input
void getSentences(SentimentAnalysis *sentences, int *count) {
    printf("Enter up to %d sentences (type 'exit' to finish):\n", MAX_SENTENCES);
    while (*count < MAX_SENTENCES) {
        printf("Sentence %d: ", *count + 1);
        fgets(sentences[*count].sentence, sizeof(sentences[*count].sentence), stdin);
        sentences[*count].sentence[strcspn(sentences[*count].sentence, "\n")] = 0; // Remove newline

        if (strcmp(sentences[*count].sentence, "exit") == 0) {
            break; // User finished input
        }

        sentences[*count].score = analyzeSentiment(sentences[*count].sentence);
        (*count)++;
    }
}

// Display the results
void displayResults(const SentimentAnalysis *sentences, int count) {
    printf("\nSentiment Analysis Results:\n");
    for (int i = 0; i < count; i++) {
        printf("Sentence: '%s' - ", sentences[i].sentence);
        if (sentences[i].score > 0) {
            printf("Sentiment: Positive\n");
        } else if (sentences[i].score < 0) {
            printf("Sentiment: Negative\n");
        } else {
            printf("Sentiment: Neutral\n");
        }
    }
}

int main() {
    SentimentAnalysis sentences[MAX_SENTENCES];
    int count = 0;

    getSentences(sentences, &count);
    displayResults(sentences, count);

    return 0;
}