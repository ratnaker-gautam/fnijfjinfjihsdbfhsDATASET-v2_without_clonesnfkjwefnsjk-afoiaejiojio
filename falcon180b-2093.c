//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50
#define SUMMARY_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void readFile(FILE *file, char *text, int maxLength) {
    char c;
    int i = 0;

    while ((c = fgetc(file))!= EOF) {
        if (isalpha(c)) {
            if (i >= maxLength - 1) {
                break;
            }
            text[i++] = tolower(c);
        }
    }

    text[i] = '\0';
}

void countWords(char *text, WordFrequency *wordFrequency, int maxWords) {
    char *token;
    int i = 0;

    token = strtok(text, ",.?!;:");

    while (token!= NULL && i < maxWords) {
        if (strlen(token) > 0) {
            wordFrequency[i].word[strlen(wordFrequency[i].word) - 1] = '\0';
            strcpy(wordFrequency[i].word, token);
            wordFrequency[i].frequency = 1;
            i++;
        }

        token = strtok(NULL, ",.?!;:");
    }
}

void sortWords(WordFrequency *wordFrequency, int numWords) {
    int i, j;
    WordFrequency temp;

    for (i = 0; i < numWords - 1; i++) {
        for (j = i + 1; j < numWords; j++) {
            if (wordFrequency[j].frequency > wordFrequency[i].frequency) {
                temp = wordFrequency[i];
                wordFrequency[i] = wordFrequency[j];
                wordFrequency[j] = temp;
            }
        }
    }
}

void generateSummary(WordFrequency *wordFrequency, int numWords, char *summary, int maxLength) {
    int i, j, k = 0;

    for (i = 0; i < numWords && k < maxLength; i++) {
        if (wordFrequency[i].frequency > 0) {
            strncat(summary, wordFrequency[i].word, strlen(wordFrequency[i].word));
            k += strlen(wordFrequency[i].word) + 1; // +1 for space
        }
    }

    summary[k - 1] = '\0';
}

int main(int argc, char **argv) {
    FILE *file;
    char text[MAX_WORD_LENGTH];
    WordFrequency wordFrequency[MAX_WORDS];
    char summary[SUMMARY_LENGTH];

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file '%s'\n", argv[1]);
        return 1;
    }

    readFile(file, text, MAX_WORD_LENGTH);

    countWords(text, wordFrequency, MAX_WORDS);

    sortWords(wordFrequency, MAX_WORDS);

    generateSummary(wordFrequency, MAX_WORDS, summary, SUMMARY_LENGTH);

    printf("Summary:\n%s\n", summary);

    fclose(file);

    return 0;
}