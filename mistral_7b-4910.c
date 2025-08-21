//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000
#define WORD_DELIMITER " ,.!?()[]{}:;\"'<>\/|\\n"

typedef struct Word {
    char *word;
    int frequency;
} Word;

void processTextFile(char *fileName) {
    FILE *file = fopen(fileName, "r");
    char text[MAX_LENGTH];
    char *token;
    Word words[100];
    int numWords = 0;

    if (file == NULL) {
        printf("Error: Unable to open file %s\n", fileName);
        exit(1);
    }

    fgets(text, MAX_LENGTH, file);
    fseek(file, SEEK_SET, 0);

    while (fgets(text, MAX_LENGTH, file) != NULL) {
        token = strtok(text, WORD_DELIMITER);
        while (token != NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].frequency++;
                    break;
                }
            }

            if (i == numWords) {
                if (numWords < 100) {
                    words[numWords].word = malloc(strlen(token) + 1);
                    strcpy(words[numWords].word, token);
                    words[numWords].frequency = 1;
                    numWords++;
                }
            }

            token = strtok(NULL, WORD_DELIMITER);
        }
    }

    fclose(file);

    printf("\nWord Frequency Table:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    processTextFile(argv[1]);

    return 0;
}