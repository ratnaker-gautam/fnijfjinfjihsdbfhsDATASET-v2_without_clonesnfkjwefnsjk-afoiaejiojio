//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int translation;
} Word;

int main() {
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Unable to open input file.\n");
        exit(1);
    }

    FILE *outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        printf("Error: Unable to open output file.\n");
        fclose(inputFile);
        exit(1);
    }

    Word words[MAX_WORDS];
    int numWords = 0;

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words in input file.\n");
            fclose(inputFile);
            fclose(outputFile);
            exit(1);
        }

        char *word = strtok(line, " ");
        while (word!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    break;
                }
            }

            if (i == numWords) {
                if (numWords >= MAX_WORDS - 1) {
                    printf("Error: Too many unique words in input file.\n");
                    fclose(inputFile);
                    fclose(outputFile);
                    exit(1);
                }

                strcpy(words[numWords].word, word);
                words[numWords].translation = -1;
                numWords++;
            }

            word = strtok(NULL, " ");
        }
    }

    fclose(inputFile);

    int numTranslations = 0;
    char translationLine[MAX_WORD_LENGTH];
    while (fgets(translationLine, MAX_WORD_LENGTH, inputFile)!= NULL) {
        if (numTranslations >= numWords) {
            break;
        }

        char *word = strtok(translationLine, " ");
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(words[i].word, word) == 0) {
                break;
            }
        }

        if (i == numWords) {
            continue;
        }

        words[i].translation = atoi(word);
        numTranslations++;
    }

    fclose(inputFile);

    for (int i = 0; i < numWords; i++) {
        fprintf(outputFile, "%s %d\n", words[i].word, words[i].translation);
    }

    fclose(outputFile);

    return 0;
}