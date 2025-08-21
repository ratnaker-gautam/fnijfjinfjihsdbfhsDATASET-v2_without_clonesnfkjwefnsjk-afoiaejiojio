//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000
#define MAX_SUMMARY_LINES 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_punctuation(char c) {
    return ispunct(c) && c != '\'';
}

int compare_word_frequency(const void *a, const void *b) {
    return ((WordFrequency*)b)->count - ((WordFrequency*)a)->count;
}

void tokenization(char *line, WordFrequency *wordFreq, int *wordCount) {
    char *token = strtok(line, " ");
    while (token != NULL) {
        to_lowercase(token);
        if (!is_punctuation(token[0])) {
            int found = 0;
            for (int i = 0; i < *wordCount; i++) {
                if (strcmp(token, wordFreq[i].word) == 0) {
                    wordFreq[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                strcpy(wordFreq[*wordCount].word, token);
                wordFreq[*wordCount].count = 1;
                (*wordCount)++;
            }
        }
        token = strtok(NULL, " ");
    }
}

void summarize_text(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Failed to open file: %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    WordFrequency wordFreq[MAX_WORDS] = {0};
    int wordCount = 0;
    char *sentences[MAX_SUMMARY_LINES] = {NULL};
    int sentenceCount = 0;

    while (fgets(line, sizeof(line), file)) {
        char *sentence = strtok(line, ".!?");
        while (sentence != NULL) {
            sentences[sentenceCount++] = strdup(sentence);
            tokenization(sentence, wordFreq, &wordCount);
            sentence = strtok(NULL, ".!?");
        }
    }
    fclose(file);

    qsort(wordFreq, wordCount, sizeof(WordFrequency), compare_word_frequency);

    printf("Word Frequencies:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordFreq[i].word, wordFreq[i].count);
    }

    printf("\nSummary:\n");
    for (int i = 0; i < sentenceCount && i < MAX_SUMMARY_LINES; i++) {
        int weight = 0;
        char *token = strtok(sentences[i], " ");
        while (token != NULL) {
            for (int j = 0; j < wordCount; j++) {
                if (strcmp(token, wordFreq[j].word) == 0) {
                    weight += wordFreq[j].count;
                    break;
                }
            }
            token = strtok(NULL, " ");
        }
        printf("Sentence %d (Weight: %d): %s.\n", i + 1, weight, sentences[i]);
    }

    for (int i = 0; i < sentenceCount; i++) {
        free(sentences[i]);
    }
}

int main(void) {
    const char *filename = "input.txt";
    summarize_text(filename);
    return 0;
}