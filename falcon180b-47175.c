//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
    char *english;
    char *cat;
} Word;

int main() {
    FILE *dictFile;
    Word words[MAX_WORDS];
    int numWords = 0;
    char line[100];
    char *token;

    // Open dictionary file
    dictFile = fopen("dictionary.txt", "r");
    if (dictFile == NULL) {
        printf("Error: could not open dictionary file.\n");
        return 1;
    }

    // Read words from dictionary file
    while (fgets(line, sizeof(line), dictFile)!= NULL) {
        token = strtok(line, ",");
        if (token == NULL) {
            continue;
        }
        words[numWords].english = strdup(token);
        token = strtok(NULL, ",");
        if (token == NULL) {
            continue;
        }
        words[numWords].cat = strdup(token);
        numWords++;
    }
    fclose(dictFile);

    // Translate input
    char input[100];
    printf("Enter text to translate:\n");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    // Split input into words
    char *word = strtok(input, " ");
    while (word!= NULL) {
        for (int i = 0; i < numWords; i++) {
            if (strcmp(word, words[i].english) == 0) {
                printf("%s ", words[i].cat);
                break;
            }
        }
        word = strtok(NULL, " ");
    }

    printf("\n");

    return 0;
}