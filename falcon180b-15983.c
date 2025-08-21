//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

void readInputFile(FILE *inputFile, struct WordFrequency words[MAX_WORDS]) {
    char line[1024];
    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        int wordCount = 0;
        char *token = strtok(line, ",.?!;");
        while (token!= NULL) {
            if (wordCount >= MAX_WORDS) {
                break;
            }
            int wordLength = strlen(token);
            if (wordLength > MAX_WORD_LENGTH) {
                wordLength = MAX_WORD_LENGTH;
            }
            strncpy(words[wordCount].word, token, wordLength);
            words[wordCount].frequency++;
            wordCount++;
            token = strtok(NULL, ",.?!;");
        }
    }
}

void calculateSentiment(struct WordFrequency words[MAX_WORDS]) {
    int positiveWords = 0;
    int negativeWords = 0;
    int neutralWords = 0;

    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency > 0) {
            char *word = words[i].word;
            if (strcmp(word, "happy") == 0 || strcmp(word, "joy") == 0 || strcmp(word, "love") == 0) {
                positiveWords++;
            } else if (strcmp(word, "sad") == 0 || strcmp(word, "anger") == 0 || strcmp(word, "hate") == 0) {
                negativeWords++;
            } else {
                neutralWords++;
            }
        }
    }

    printf("Positive words: %d\n", positiveWords);
    printf("Negative words: %d\n", negativeWords);
    printf("Neutral words: %d\n", neutralWords);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    struct WordFrequency words[MAX_WORDS];
    readInputFile(inputFile, words);
    calculateSentiment(words);

    fclose(inputFile);
    return 0;
}