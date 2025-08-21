//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: surrealist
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

void readSentences(char *filename, char sentences[MAX_SENTENCES][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    int sentenceCount = 0;

    if (file == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    while (fgets(sentences[sentenceCount], MAX_WORD_LENGTH, file)!= NULL) {
        sentenceCount++;
    }

    fclose(file);
}

void countWords(char sentences[MAX_SENTENCES][MAX_WORD_LENGTH], WordCount words[MAX_WORDS]) {
    int wordCount = 0;

    for (int i = 0; i < MAX_SENTENCES; i++) {
        char *sentence = sentences[i];
        char *token = strtok(sentence, ",.!?;:");

        while (token!= NULL) {
            if (wordCount >= MAX_WORDS) {
                printf("Error: too many words in the document\n");
                exit(1);
            }

            int length = strlen(token);

            if (length > MAX_WORD_LENGTH) {
                printf("Error: word '%s' is too long\n", token);
                exit(1);
            }

            strcpy(words[wordCount].word, token);
            words[wordCount].count = 1;
            wordCount++;

            token = strtok(NULL, ",.!?;:");
        }
    }
}

void printWordCounts(WordCount words[MAX_WORDS]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char sentences[MAX_SENTENCES][MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];

    readSentences(argv[1], sentences);
    countWords(sentences, words);
    printWordCounts(words);

    return 0;
}