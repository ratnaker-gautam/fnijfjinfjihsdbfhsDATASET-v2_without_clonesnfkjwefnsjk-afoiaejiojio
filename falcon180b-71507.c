//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    FILE *inputFile;
    char line[1000];
    char word[MAX_WORD_LEN];
    int i, j;
    WordCount words[MAX_WORDS];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    for (i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        for (j = 0; j < strlen(line); j++) {
            if (isalpha(line[j])) {
                if (j == 0) {
                    strcpy(word, "");
                }
                strcat(word, line[j]);
            } else {
                if (strlen(word) > 0) {
                    for (i = 0; i < MAX_WORDS; i++) {
                        if (strcmp(words[i].word, word) == 0) {
                            words[i].count++;
                            break;
                        }
                    }
                    if (i == MAX_WORDS) {
                        strcpy(words[0].word, word);
                        words[0].count++;
                        for (i = 1; i < MAX_WORDS; i++) {
                            strcpy(words[i].word, "");
                            words[i].count = 0;
                        }
                    }
                }
                strcpy(word, "");
            }
        }
    }

    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    fclose(inputFile);

    return 0;
}