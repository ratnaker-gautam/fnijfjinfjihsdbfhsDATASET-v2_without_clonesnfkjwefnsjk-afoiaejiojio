//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int numWords = 0;
    int i;

    if ((file = fopen("sherlock.txt", "r")) == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                strncpy(words[numWords].word, token, MAX_WORD_LENGTH);
                words[numWords].count = 1;
                numWords++;
                if (numWords == MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    exit(1);
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Indexing complete.\n");

    return 0;
}