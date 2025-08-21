//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct {
    char *english;
    char *alien;
} Word;

int main() {
    FILE *dictFile;
    Word words[MAX_WORDS];
    int numWords = 0;
    char line[1024];
    char *token;

    // Open dictionary file
    dictFile = fopen("dictionary.txt", "r");
    if (dictFile == NULL) {
        printf("Error opening dictionary file.\n");
        return 1;
    }

    // Read words from file
    while (fgets(line, sizeof(line), dictFile)) {
        token = strtok(line, " \t\r\n");
        if (token == NULL)
            continue;
        if (numWords >= MAX_WORDS) {
            printf("Dictionary too large.\n");
            return 1;
        }
        words[numWords].english = strdup(token);
        words[numWords].alien = NULL;
        numWords++;
    }
    fclose(dictFile);

    // Translate English to Alien
    char input[1024];
    while (fgets(input, sizeof(input), stdin)) {
        token = strtok(input, " \t\r\n");
        while (token!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].english) == 0) {
                    if (words[i].alien == NULL) {
                        words[i].alien = strdup(token);
                    }
                    printf("%s -> %s\n", token, words[i].alien);
                    break;
                }
            }
            if (i == numWords) {
                printf("%s not found in dictionary.\n", token);
            }
            token = strtok(NULL, " \t\r\n");
        }
    }

    return 0;
}