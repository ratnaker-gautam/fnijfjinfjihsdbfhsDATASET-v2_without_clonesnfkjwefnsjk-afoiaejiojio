//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

// Struct to store word and its frequency
typedef struct {
    char word[WORD_LENGTH];
    int freq;
} WordFreq;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int main() {
    FILE *fp;
    WordFreq words[MAX_WORDS];
    int numWords = 0;

    if ((fp = fopen("input.txt", "r")) == NULL) {
        printf("Unable to open file.\n");
        return 1;
    }

    char line[1024], word[WORD_LENGTH];
    while (fgets(line, sizeof(line), fp)) {
        toLowerCase(line);
        char *token = strtok(line, " ,.!");
        while (token != NULL) {
            strcpy(word, token);
            int isWordExists = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].freq++;
                    isWordExists = 1;
                    break;
                }
            }
            if (!isWordExists) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    fclose(fp);
                    return 1;
                }
                strcpy(words[numWords].word, word);
                words[numWords++].freq = 1;
            }
            token = strtok(NULL, " ,.!");
        }
    }

    fclose(fp);

    printf("\nWord Frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s : %d\n", words[i].word, words[i].freq);
    }

    return 0;
}