//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordFrequency words[MAX_WORDS];

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int length = strlen(token);
            if (length > MAX_WORD_LENGTH) {
                length = MAX_WORD_LENGTH - 1;
            }
            strncpy(word, token, length);
            word[length] = '\0';
            wordCount++;

            WordFrequency *foundWord = NULL;
            for (int i = 0; i < wordCount; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    foundWord = &words[i];
                    break;
                }
            }

            if (foundWord == NULL) {
                if (wordCount == MAX_WORDS) {
                    printf("Error: maximum number of words reached.\n");
                    exit(1);
                }
                strcpy(words[wordCount].word, word);
                words[wordCount].count = 1;
            } else {
                foundWord->count++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    qsort(words, wordCount, sizeof(WordFrequency), compareWords);

    printf("Word\t\tFrequency\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s\t\t%d\n", words[i].word, words[i].count);
    }

    fclose(inputFile);
    return 0;
}