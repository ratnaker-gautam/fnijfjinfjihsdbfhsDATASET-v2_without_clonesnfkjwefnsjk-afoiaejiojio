//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *inputFile;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            if (strlen(token) > 0) {
                for (i = 0; i < strlen(token); i++) {
                    if (!isalpha(token[i])) {
                        token[i] = '\0';
                        break;
                    }
                }

                if (i > 0) {
                    strcpy(word, token);
                    word[i] = '\0';
                } else {
                    strcpy(word, token);
                }

                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words exceeded.\n");
                    break;
                }

                for (i = 0; i < numWords; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }

                if (i == numWords) {
                    strcpy(words[numWords].word, word);
                    words[numWords].count = 1;
                    numWords++;
                }
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    printf("Word\tFrequency\n");

    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}