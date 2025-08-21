//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCES 1000
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readSentences(char* filename, char sentences[MAX_SENTENCES][MAX_WORD_LENGTH]) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    int sentenceCount = 0;
    char sentence[MAX_WORD_LENGTH];
    while (fgets(sentence, MAX_WORD_LENGTH, file)!= NULL) {
        if (sentenceCount >= MAX_SENTENCES) {
            printf("Maximum number of sentences reached.\n");
            break;
        }
        strcpy(sentences[sentenceCount], sentence);
        sentenceCount++;
    }

    fclose(file);
}

void countWords(char sentences[MAX_SENTENCES][MAX_WORD_LENGTH], WordCount words[MAX_WORDS]) {
    int wordCount = 0;
    for (int i = 0; i < MAX_SENTENCES; i++) {
        if (sentences[i][0] == '\0') {
            break;
        }
        char* token = strtok(sentences[i], ",.!?;:");
        while (token!= NULL) {
            if (wordCount >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }
            strcpy(words[wordCount].word, token);
            words[wordCount].count++;
            wordCount++;
            token = strtok(NULL, ",.!?;:");
        }
    }
}

void printWordCounts(WordCount words[MAX_WORDS]) {
    printf("Word\tCount\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0] == '\0') {
            break;
        }
        printf("%s\t%d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    char sentences[MAX_SENTENCES][MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];

    readSentences(argv[1], sentences);
    countWords(sentences, words);
    printWordCounts(words);

    return 0;
}