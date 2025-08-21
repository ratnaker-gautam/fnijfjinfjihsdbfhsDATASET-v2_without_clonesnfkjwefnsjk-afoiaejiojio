//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

int main() {
    Word words[MAX_WORDS];
    int numWords = 0;

    FILE *file = fopen("text.txt", "r");

    if (file == NULL) {
        printf("Could not open file.\n");
        return 1;
    }

    char line[1024];
    char word[WORD_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        toLower(line);
        char *token = strtok(line, " .,\n\t");
        while (token != NULL) {
            strncpy(word, token, sizeof(word));
            word[sizeof(word) - 1] = '\0'; // null terminate

            int isDuplicate = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    isDuplicate = 1;
                    break;
                }
            }

            if (!isDuplicate) {
                words[numWords].count = 1;
                strcpy(words[numWords].word, word);
                numWords++;
            }

            token = strtok(NULL, " .,\n\t");
        }
    }

    fclose(file);

    printf("Word Frequency Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s : %d\n", words[i].word, words[i].count);
    }

    return 0;
}