//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MIN_WORD_LENGTH 4
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    Word *wordA = (Word *) a;
    Word *wordB = (Word *) b;
    return wordB->count - wordA->count;
}

int main() {
    FILE *inputFile;
    char line[256];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    Word words[MAX_WORDS];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            int i;
            for (i = 0; i < strlen(token) && isalpha(token[i]); i++) {
                word[i] = tolower(token[i]);
            }
            word[i] = '\0';

            if (strlen(word) >= MIN_WORD_LENGTH && strlen(word) <= MAX_WORD_LENGTH) {
                int found = 0;
                int j;
                for (j = 0; j < wordCount; j++) {
                    if (strcmp(words[j].word, word) == 0) {
                        words[j].count++;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    strcpy(words[wordCount].word, word);
                    words[wordCount].count = 1;
                    wordCount++;
                }
            }

            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(inputFile);

    qsort(words, wordCount, sizeof(Word), compareWords);

    printf("Word\tCount\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}