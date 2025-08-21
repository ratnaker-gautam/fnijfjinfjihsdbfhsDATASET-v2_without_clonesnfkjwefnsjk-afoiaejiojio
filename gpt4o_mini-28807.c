//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_SENTENCES 100
#define MAX_LENGTH 1000

typedef struct {
    char word[50];
    int count;
} WordFreq;

typedef struct {
    char sentence[MAX_LENGTH];
    int score;
} Sentence;

WordFreq wordFreqs[MAX_WORDS];
Sentence sentences[MAX_SENTENCES];
int wordCount = 0, sentenceCount = 0;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isWord(char c) {
    return isalpha(c) || c == '\'';
}

void addWord(char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(wordFreqs[i].word, word) == 0) {
            wordFreqs[i].count++;
            return;
        }
    }
    strcpy(wordFreqs[wordCount].word, word);
    wordFreqs[wordCount].count = 1;
    wordCount++;
}

void parseText(FILE *file) {
    char buffer[MAX_LENGTH];
    while (fgets(buffer, sizeof(buffer), file)) {
        toLowerCase(buffer);
        char *token = strtok(buffer, ".!?");
        while (token != NULL) {
            // Store sentences
            strcpy(sentences[sentenceCount].sentence, token);
            sentences[sentenceCount].score = 0;
            sentenceCount++;
            // Tokenize sentence into words
            char *word = strtok(token, " ,;:\"");
            while (word != NULL) {
                // Only add valid words
                if (isWord(word[0])) {
                    addWord(word);
                }
                word = strtok(NULL, " ,;:\"");
            }
            token = strtok(NULL, ".!?");
        }
    }
}

void scoreSentences() {
    for (int i = 0; i < sentenceCount; i++) {
        char *word = strtok(sentences[i].sentence, " ,;:\"");
        while (word != NULL) {
            for (int j = 0; j < wordCount; j++) {
                if (strcmp(wordFreqs[j].word, word) == 0) {
                    sentences[i].score += wordFreqs[j].count;
                }
            }
            word = strtok(NULL, " ,;:\"");
        }
    }
}

void sortSentences() {
    for (int i = 0; i < sentenceCount - 1; i++) {
        for (int j = i + 1; j < sentenceCount; j++) {
            if (sentences[i].score < sentences[j].score) {
                Sentence temp = sentences[i];
                sentences[i] = sentences[j];
                sentences[j] = temp;
            }
        }
    }
}

void printSummary() {
    printf("Summary:\n");
    for (int i = 0; i < sentenceCount && i < 5; i++) {
        printf("%s.\n", sentences[i].sentence);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <textfile>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        exit(1);
    }

    parseText(file);
    fclose(file);
    
    scoreSentences();
    sortSentences();
    printSummary();

    return 0;
}