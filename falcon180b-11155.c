//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage:./spellchecker <filename>\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[100];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Too many words.\n");
                return 1;
            }
            WordCount wc;
            strcpy(wc.word, word);
            wc.count = 0;
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, wc.word) == 0) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                strcpy(words[numWords].word, wc.word);
                numWords++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Enter a word to check: ");
    char wordToCheck[MAX_WORD_LENGTH];
    fgets(wordToCheck, sizeof(wordToCheck), stdin);
    wordToCheck[strcspn(wordToCheck, "\n")] = '\0';

    int found = 0;
    for (int i = 0; i < numWords; i++) {
        if (strcmp(words[i].word, wordToCheck) == 0) {
            found = 1;
            break;
        }
    }

    if (found) {
        printf("%s is spelled correctly.\n", wordToCheck);
    } else {
        printf("%s is spelled incorrectly.\n", wordToCheck);
    }

    return 0;
}