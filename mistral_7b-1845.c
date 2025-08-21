//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char str[WORD_LENGTH];
    int count;
} Word;

void toLower(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int countWords(char *line, Word words[]) {
    int numWords = 0;
    Word currentWord = {0};

    for (int i = 0; line[i] != '\0'; i++) {
        if (isspace(line[i])) {
            if (currentWord.count > 0) {
                strcpy(words[numWords].str, currentWord.str);
                words[numWords++].count = currentWord.count;
                memset(&currentWord, 0, sizeof(Word));
            }
        } else {
            toLower(&line[i]);
            strncpy(currentWord.str, &line[i], WORD_LENGTH);
            currentWord.count++;
        }
    }

    if (currentWord.count > 0) {
        strcpy(words[numWords].str, currentWord.str);
        words[numWords++].count = currentWord.count;
    }

    return numWords;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    Word words[MAX_WORDS];
    int numWords = 0;
    char line[1024];

    while (fgets(line, sizeof(line), file)) {
        numWords = countWords(line, words);
    }

    fclose(file);

    int totalWords = numWords;
    int totalChars = 0;

    for (int i = 0; i < numWords; i++) {
        totalChars += strlen(words[i].str);
    }

    double averageWordLength = (double) totalChars / totalWords;

    printf("Total words: %d\n", totalWords);
    printf("Total characters: %d\n", totalChars);
    printf("Average word length: %.2f\n", averageWordLength);

    for (int i = 0; i < numWords; i++) {
        double infoContent = log2(words[i].count + 1) * words[i].count;
        printf("%s: %.2f bits\n", words[i].str, infoContent);
    }

    return 0;
}