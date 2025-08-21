//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 20
#define MAX_WORD_COUNT 1000
#define MAX_LINE_LEN 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    char line[MAX_LINE_LEN];
    WordCount words[MAX_WORD_COUNT];
    int wordCount = 0;

    while (fgets(line, MAX_LINE_LEN, inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < wordCount; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == wordCount) {
                if (wordCount >= MAX_WORD_COUNT) {
                    printf("Error: Too many unique words in input file.\n");
                    exit(1);
                }
                strcpy(words[wordCount].word, token);
                words[wordCount].count = 1;
                wordCount++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    printf("Enter the word to translate: ");
    char wordToTranslate[MAX_WORD_LEN];
    fgets(wordToTranslate, MAX_WORD_LEN, stdin);
    wordToTranslate[strcspn(wordToTranslate, "\n")] = '\0';

    int i;
    for (i = 0; i < wordCount; i++) {
        if (strcmp(wordToTranslate, words[i].word) == 0) {
            printf("Translation: %s\n", words[i].word);
            break;
        }
    }

    if (i == wordCount) {
        printf("No translation found.\n");
    }

    return 0;
}