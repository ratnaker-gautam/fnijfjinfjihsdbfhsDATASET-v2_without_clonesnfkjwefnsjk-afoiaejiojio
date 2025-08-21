//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 50
#define MAX_SENTENCE_LEN 1000
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

typedef struct {
    char sentence[MAX_SENTENCE_LEN];
    int wordCount;
    WordCount words[MAX_WORD_COUNT];
} SentenceInfo;

void initializeSentenceInfo(SentenceInfo* sentenceInfo) {
    strcpy(sentenceInfo->sentence, "");
    sentenceInfo->wordCount = 0;
    for (int i = 0; i < MAX_WORD_COUNT; i++) {
        strcpy(sentenceInfo->words[i].word, "");
        sentenceInfo->words[i].count = 0;
    }
}

void addWord(SentenceInfo* sentenceInfo, char* word) {
    int wordLen = strlen(word);
    if (wordLen > MAX_WORD_LEN) {
        printf("Error: word '%s' is too long.\n", word);
        exit(1);
    }
    strcpy(sentenceInfo->words[sentenceInfo->wordCount].word, word);
    sentenceInfo->words[sentenceInfo->wordCount].count++;
    sentenceInfo->wordCount++;
}

void printSentenceInfo(SentenceInfo* sentenceInfo) {
    printf("Sentence: %s\n", sentenceInfo->sentence);
    printf("Word count: %d\n", sentenceInfo->wordCount);
    for (int i = 0; i < sentenceInfo->wordCount; i++) {
        printf("Word %d: %s (%d)\n", i, sentenceInfo->words[i].word, sentenceInfo->words[i].count);
    }
}

int main() {
    SentenceInfo sentenceInfo;
    initializeSentenceInfo(&sentenceInfo);
    char sentence[MAX_SENTENCE_LEN];
    while (fgets(sentence, MAX_SENTENCE_LEN, stdin)!= NULL) {
        int wordCount = 0;
        char word[MAX_WORD_LEN];
        char* token = strtok(sentence, " ");
        while (token!= NULL) {
            strcpy(word, token);
            addWord(&sentenceInfo, word);
            wordCount++;
            token = strtok(NULL, " ");
        }
        if (wordCount == 1) {
            printf("Error: sentence must contain more than one word.\n");
            exit(1);
        }
        if (wordCount > MAX_WORD_COUNT) {
            printf("Error: sentence contains too many words.\n");
            exit(1);
        }
    }
    printSentenceInfo(&sentenceInfo);
    return 0;
}