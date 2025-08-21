//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_SIZE 50

typedef struct Word {
    char word[WORD_SIZE];
    int count;
} Word;

Word wordList[MAX_WORDS];
int numWords = 0;

void addWord(char *word) {
    int i;

    for (i = 0; i < numWords; i++) {
        if (strcmp(wordList[i].word, word) == 0) {
            wordList[i].count++;
            return;
        }
    }

    if (numWords == MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }

    strcpy(wordList[numWords].word, word);
    wordList[numWords].count = 1;
    numWords++;
}

int main(int argc, char **argv) {
    char *inputFile = argv[1];
    FILE *file;
    char buffer[1024];
    char *token;
    int length;

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(inputFile, "r");

    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        token = strtok(buffer, " .,;:!?\n");

        while (token != NULL) {
            length = strlen(token);

            if (length > 0 && isalpha(token[0])) {
                for (; isalnum(token[length - 1]); length--) {}
                token[length] = '\0';
                addWord(token);
            }

            token = strtok(NULL, " .,;:!?\n");
        }
    }

    fclose(file);

    printf("\nWord count:\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s : %d\n", wordList[i].word, wordList[i].count);
    }

    return 0;
}