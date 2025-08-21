//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i, j;

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        i = 0;
        while ((word[i] = toupper(line[i]))!= '\0' && i < MAX_WORD_LENGTH) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
            i++;
        }

        if (strlen(word) > 0) {
            for (j = 0; j < numWords; j++) {
                if (strcmp(word, words[j].word) == 0) {
                    words[j].count++;
                    break;
                }
            }

            if (j == numWords) {
                if (numWords == MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    break;
                }

                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}