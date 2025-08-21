//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char buffer[1024];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");

    if (inputFile == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), inputFile)!= NULL) {
        char *token = strtok(buffer, ",.?!;:");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: too many words in file\n");
                fclose(inputFile);
                return 1;
            }

            int len = strlen(token);
            if (len > MAX_WORD_LENGTH) {
                printf("Error: word '%s' is too long\n", token);
                fclose(inputFile);
                return 1;
            }

            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}