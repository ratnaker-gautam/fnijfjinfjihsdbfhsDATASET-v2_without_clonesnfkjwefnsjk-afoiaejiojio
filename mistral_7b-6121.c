//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void processWord(Word *words, char *line) {
    int i;
    char *token;

    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, line) == 0) {
            words[i].count++;
            return;
        }
    }

    for (i = 0; i < MAX_WORDS - 1; i++) {
        if (strcmp(words[i].word, "") == 0) {
            strcpy(words[i].word, line);
            words[i].count = 1;
            return;
        }
    }

    Word newWord;
    strcpy(newWord.word, line);
    words[i++] = newWord;

    if (i == MAX_WORDS) {
        Word *newWords = realloc(words, sizeof(Word) * (MAX_WORDS + 100));
        if (newWords == NULL) {
            printf("Error: unable to allocate memory.\n");
            exit(1);
        }
        words = newWords;

        processWord(words, line);
    }
}

int main() {
    Word *words = calloc(MAX_WORDS, sizeof(Word));
    if (words == NULL) {
        printf("Error: unable to allocate memory.\n");
        exit(1);
    }

    FILE *file;
    char filename[100];

    printf("Enter the filename: ");
    scanf("%s", filename);

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: unable to open the file.\n");
        free(words);
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        char *lineCopy = strdup(line);
        size_t len = strlen(lineCopy);
        if (line[len - 1] == '\n') line[len - 1] = '\0';

        processWord(words, lineCopy);
        free(lineCopy);
    }

    fclose(file);

    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count == 0) break;
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    free(words);

    return 0;
}