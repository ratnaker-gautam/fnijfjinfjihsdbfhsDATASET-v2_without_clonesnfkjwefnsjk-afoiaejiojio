//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1024
#define POS_WORDS 5
#define NEG_WORDS 5

// Predefined list of positive and negative words
const char *positiveWords[POS_WORDS] = {"happy", "good", "joy", "fantastic", "wonderful"};
const char *negativeWords[NEG_WORDS] = {"sad", "bad", "terrible", "horrible", "awful"};

int isPositive(const char *word) {
    for (int i = 0; i < POS_WORDS; i++) {
        if (strcmp(word, positiveWords[i]) == 0) {
            return 1; // Positive word
        }
    }
    return 0; // Not a positive word
}

int isNegative(const char *word) {
    for (int i = 0; i < NEG_WORDS; i++) {
        if (strcmp(word, negativeWords[i]) == 0) {
            return 1; // Negative word
        }
    }
    return 0; // Not a negative word
}

void analyzeSentiment(FILE *file) {
    char line[MAX_LINE_LENGTH];
    int positiveCount = 0;
    int negativeCount = 0;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        while (token) {
            if (isPositive(token)) {
                positiveCount++;
            } else if (isNegative(token)) {
                negativeCount++;
            }
            token = strtok(NULL, " \n");
        }
    }

    printf("Positive Words Count: %d\n", positiveCount);
    printf("Negative Words Count: %d\n", negativeCount);

    if (positiveCount > negativeCount) {
        printf("Overall Sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    analyzeSentiment(file);
    fclose(file);

    return EXIT_SUCCESS;
}