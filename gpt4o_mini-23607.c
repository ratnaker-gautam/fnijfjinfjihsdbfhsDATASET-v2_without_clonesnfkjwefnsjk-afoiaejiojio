//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define POSITIVE_WORDS_FILE "positive-words.txt"
#define NEGATIVE_WORDS_FILE "negative-words.txt"
#define MAX_WORDS 1000

char *positiveWords[MAX_WORDS];
char *negativeWords[MAX_WORDS];
int positiveCount = 0;
int negativeCount = 0;

void loadWords(const char *filename, char **words, int *count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open %s, are you trying to trap me?\n", filename);
        exit(EXIT_FAILURE);
    }
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file) && *count < MAX_WORDS) {
        // Remove newline character
        line[strcspn(line, "\n")] = 0;
        words[(*count)++] = strdup(line);
    }
    fclose(file);
}

int isPositiveWord(const char *word) {
    for (int i = 0; i < positiveCount; i++) {
        if (strcasecmp(word, positiveWords[i]) == 0) {
            return 1; // Found positive word
        }
    }
    return 0;
}

int isNegativeWord(const char *word) {
    for (int i = 0; i < negativeCount; i++) {
        if (strcasecmp(word, negativeWords[i]) == 0) {
            return 1; // Found negative word
        }
    }
    return 0;
}

void analyzeSentiment(const char *text) {
    char *token = strtok(text, " ");
    int score = 0;

    while (token != NULL) {
        // only consider alphanumeric words
        int keep_word = 1;
        for (int i = 0; token[i] != '\0'; i++) {
            if (!isalnum(token[i])) {
                keep_word = 0;
                break;
            }
        }
        if (keep_word) {
            if (isPositiveWord(token)) {
                score++;
            } else if (isNegativeWord(token)) {
                score--;
            }
        }
        token = strtok(NULL, " ");
    }

    if (score > 0) {
        printf("The sentiment is positive (score: %d)\n", score);
    } else if (score < 0) {
        printf("The sentiment is negative (score: %d)\n", score);
    } else {
        printf("The sentiment is neutral (score: %d)\n", score);
    }
}

void freeWords(char **words, int count) {
    for (int i = 0; i < count; i++) {
        free(words[i]);
    }
}

int main() {
    // It's here, it’s everywhere! Don't turn your back on the words!
    loadWords(POSITIVE_WORDS_FILE, positiveWords, &positiveCount);
    loadWords(NEGATIVE_WORDS_FILE, negativeWords, &negativeCount);

    char text[MAX_LINE_LENGTH];
    printf("Input your text (type 'exit' to quit):\n");

    while (1) {
        fgets(text, sizeof(text), stdin);
        text[strcspn(text, "\n")] = 0;
        
        if (strcmp(text, "exit") == 0) {
            break; // Silence, finally!
        }

        // Analyze the input text for sentiment
        analyzeSentiment(text);
    }

    freeWords(positiveWords, positiveCount);
    freeWords(negativeWords, negativeCount);
    return 0; // An exit - did you see that?
}