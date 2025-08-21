//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    struct Word words[MAX_WORDS];
    int numWords = 0;
    int i;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                strncpy(word, &line[i], MAX_WORD_LENGTH);
                word[strcspn(word, " \n\t\r")] = '\0';
                if (strlen(word) > 0) {
                    for (int j = 0; j < numWords; j++) {
                        if (strcmp(word, words[j].word) == 0) {
                            words[j].count++;
                            break;
                        }
                    }
                    if (numWords < MAX_WORDS) {
                        strncpy(words[numWords].word, word, MAX_WORD_LENGTH);
                        words[numWords].count = 1;
                        numWords++;
                    }
                }
            }
        }
    }

    fclose(inputFile);

    printf("Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}