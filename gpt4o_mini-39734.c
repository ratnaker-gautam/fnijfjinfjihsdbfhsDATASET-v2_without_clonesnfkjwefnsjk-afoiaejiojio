//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCES 100
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define MAX_SUMMARY_LENGTH 500

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char sentence[MAX_SUMMARY_LENGTH];
    int score;
} SentenceScore;

WordCount wordCounts[MAX_WORDS];
int wordCountSize = 0;
SentenceScore sentences[MAX_SENTENCES];
int sentenceCount = 0;

void toLowerCase(char *str) {
    for(int i = 0; str[i]; i++){
        str[i] = tolower(str[i]);
    }
}

int findWordCount(const char *word) {
    for (int i = 0; i < wordCountSize; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void addWord(const char *word) {
    int index = findWordCount(word);
    if (index != -1) {
        wordCounts[index].count++;
    } else {
        strcpy(wordCounts[wordCountSize].word, word);
        wordCounts[wordCountSize].count = 1;
        wordCountSize++;
    }
}

void analyzeText(const char *text) {
    char *sentence = strtok(text, ".!?");
    while (sentence != NULL) {
        strcpy(sentences[sentenceCount].sentence, sentence);
        sentences[sentenceCount].score = 0;
        char *word = strtok(sentence, " ,;:\"()\n");
        while (word != NULL) {
            toLowerCase(word);
            addWord(word);
            word = strtok(NULL, " ,;:\"()\n");
        }
        sentenceCount++;
        sentence = strtok(NULL, ".!?");
    }
}

void scoreSentences() {
    for (int i = 0; i < sentenceCount; i++) {
        char *word = strtok(sentences[i].sentence, " ,;:\"()\n");
        while (word != NULL) {
            toLowerCase(word);
            int index = findWordCount(word);
            if (index != -1) {
                sentences[i].score += wordCounts[index].count;
            }
            word = strtok(NULL, " ,;:\"()\n");
        }
    }
}

int compareSentences(const void *a, const void *b) {
    return ((SentenceScore *)b)->score - ((SentenceScore *)a)->score;
}

void printSummary(int summaryLength) {
    printf("Summary:\n");
    for (int i = 0; i < summaryLength && i < sentenceCount; i++) {
        printf("%s.\n", sentences[i].sentence);
    }
}

int main() {
    FILE *file;
    char text[MAX_SUMMARY_LENGTH * MAX_SENTENCES];

    file = fopen("input.txt", "r");
    if (!file) {
        perror("Unable to open file");
        return EXIT_FAILURE;
    }

    fread(text, sizeof(char), sizeof(text), file);
    fclose(file);
    
    analyzeText(text);
    scoreSentences();
    
    qsort(sentences, sentenceCount, sizeof(SentenceScore), compareSentences);
    printSummary(5);  // Print top 5 sentences as summary
    
    return EXIT_SUCCESS;
}