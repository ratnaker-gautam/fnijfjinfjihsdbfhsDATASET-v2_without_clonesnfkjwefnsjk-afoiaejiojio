//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define POSITIVE_WORDS 10
#define NEGATIVE_WORDS 10

const char *positiveWords[POSITIVE_WORDS] = {
    "happy", "joy", "love", "excellent", "great", 
    "fantastic", "wonderful", "amazing", "positive", "success"
};

const char *negativeWords[NEGATIVE_WORDS] = {
    "sad", "hate", "terrible", "awful", "bad", 
    "horrible", "poor", "failure", "negative", "disaster"
};

int analyzeSentiment(char *line) {
    int score = 0;
    char *word;

    // Convert line to lowercase for comparison
    for (int i = 0; line[i]; i++) {
        line[i] = tolower(line[i]);
    }

    // Tokenize the line to extract words
    word = strtok(line, " ,.!?;");
    while (word != NULL) {
        // Check for positive words
        for (int i = 0; i < POSITIVE_WORDS; i++) {
            if (strcmp(word, positiveWords[i]) == 0) {
                score++;
            }
        }
        // Check for negative words
        for (int i = 0; i < NEGATIVE_WORDS; i++) {
            if (strcmp(word, negativeWords[i]) == 0) {
                score--;
            }
        }
        word = strtok(NULL, " ,.!?;");
    }
    return score;
}

void printSentimentResult(int score) {
    if (score > 0) {
        printf("The sentiment is positive (Score: %d)\n", score);
    } else if (score < 0) {
        printf("The sentiment is negative (Score: %d)\n", score);
    } else {
        printf("The sentiment is neutral (Score: %d)\n", score);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int totalScore = 0, lineCount = 0;

    // Read each line from the file and analyze the sentiment
    while (fgets(line, sizeof(line), file)) {
        lineCount++;
        totalScore += analyzeSentiment(line);
    }

    fclose(file);

    printf("Total Sentiment Analysis Result:\n");
    printSentimentResult(totalScore);

    if (lineCount > 0) {
        float averageScore = (float)totalScore / lineCount;
        printf("Average Sentiment Score per line: %.2f\n", averageScore);
    }

    return 0;
}