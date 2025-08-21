//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: satisfied
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_WORD_LENGTH 50
#define NUM_WORDS 1000
#define NUM_SPAM_WORDS 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char word[MAX_WORD_LENGTH];
    int isSpam;
} SpamWord;

void LoadSpamWords(SpamWord *spamWords) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    int i = 0;
    fp = fopen("spam_words.txt", "r");
    if(fp == NULL) {
        printf("Error loading spam words file\n");
        exit(1);
    }
    while(fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        strcpy(spamWords[i].word, line);
        spamWords[i].isSpam = 1;
        i++;
    }
    fclose(fp);
}

void LoadWords(WordCount *wordCounts) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    int i = 0;
    fp = fopen("words.txt", "r");
    if(fp == NULL) {
        printf("Error loading words file\n");
        exit(1);
    }
    while(fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        strcpy(wordCounts[i].word, line);
        wordCounts[i].count = 0;
        i++;
    }
    fclose(fp);
}

int CompareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void CountWords(char *text, WordCount *wordCounts, int numWords) {
    char *token;
    int i;
    token = strtok(text, ",.?!;:");
    while(token!= NULL) {
        for(i = 0; i < numWords; i++) {
            if(strcmp(wordCounts[i].word, token) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if(i == numWords) {
            printf("Unknown word: %s\n", token);
        }
        token = strtok(NULL, ",.?!;:");
    }
}

int IsSpam(SpamWord *spamWords, WordCount *wordCounts, int numWords) {
    int i, j, spamCount = 0;
    for(i = 0; i < numWords; i++) {
        for(j = 0; j < NUM_SPAM_WORDS; j++) {
            if(strcmp(spamWords[j].word, wordCounts[i].word) == 0) {
                spamCount++;
            }
        }
    }
    if(spamCount >= NUM_SPAM_WORDS) {
        return 1;
    }
    return 0;
}

int main() {
    SpamWord spamWords[NUM_SPAM_WORDS];
    WordCount wordCounts[NUM_WORDS];
    char text[10000];
    int i;
    LoadSpamWords(spamWords);
    LoadWords(wordCounts);
    printf("Enter text to analyze:\n");
    fgets(text, 10000, stdin);
    CountWords(text, wordCounts, NUM_WORDS);
    if(IsSpam(spamWords, wordCounts, NUM_WORDS)) {
        printf("Text is spam\n");
    }
    else {
        printf("Text is not spam\n");
    }
    return 0;
}