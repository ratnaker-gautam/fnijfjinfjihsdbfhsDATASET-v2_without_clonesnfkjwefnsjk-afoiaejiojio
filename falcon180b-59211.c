//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        char *token = strtok(sentence, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            if (strlen(word) > 0) {
                int j;
                for (j = 0; j < numWords; j++) {
                    if (strcmp(words[j].word, word) == 0) {
                        words[j].count++;
                        break;
                    }
                }
                if (j == numWords) {
                    strcpy(words[numWords].word, word);
                    words[numWords].count = 1;
                    numWords++;
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    printf("Total number of words: %d\n", numWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}