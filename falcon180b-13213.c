//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 200

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int wordCount;
    WordCount words[MAX_WORD_LENGTH];
} SentenceCount;

void processWord(char* word) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (isalpha(word[i])) {
            word[i] = tolower(word[i]);
        }
    }
}

void countWords(char* sentence, int wordCount, WordCount words[MAX_WORD_LENGTH]) {
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        processWord(word);
        int index = 0;
        while (index < wordCount && strcmp(words[index].word, word)!= 0) {
            index++;
        }
        if (index == wordCount) {
            strcpy(words[wordCount].word, word);
            words[wordCount].count = 1;
            wordCount++;
        } else {
            words[index].count++;
        }
        word = strtok(NULL, " ");
    }
}

void countSentences(char* text, int sentenceCount, SentenceCount sentences[MAX_SENTENCE_LENGTH]) {
    char* sentence = strtok(text, ".");
    while (sentence!= NULL) {
        int wordCount = 0;
        countWords(sentence, wordCount, sentences[sentenceCount].words);
        sentences[sentenceCount].wordCount = wordCount;
        sentenceCount++;
        sentence = strtok(NULL, ".");
    }
}

void printSentences(SentenceCount sentences[MAX_SENTENCE_LENGTH], int sentenceCount) {
    int i;
    for (i = 0; i < sentenceCount; i++) {
        printf("Sentence %d: %s\n", i + 1, sentences[i].sentence);
        int j;
        for (j = 0; j < sentences[i].wordCount; j++) {
            printf("\t%s: %d\n", sentences[i].words[j].word, sentences[i].words[j].count);
        }
    }
}

int main() {
    char text[MAX_SENTENCE_LENGTH * 100];
    printf("Enter text:\n");
    fgets(text, sizeof(text), stdin);
    int sentenceCount = 0;
    SentenceCount sentences[MAX_SENTENCE_LENGTH];
    countSentences(text, sentenceCount, sentences);
    printSentences(sentences, sentenceCount);
    return 0;
}