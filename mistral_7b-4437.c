//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define BUFFER_SIZE 1024

typedef struct Word {
    char *word;
    int count;
} Word;

void toLower(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int compareWords(const void *a, const void *b) {
    return strcmp(((Word *)a)->word, ((Word *)b)->word);
}

void addWord(Word **words, char *word, int *numWords) {
    int i;
    for (i = 0; i < *numWords; i++) {
        if (strcmp((*words)[i].word, word) == 0) {
            (*words)[i].count++;
            return;
        }
    }

    *words = realloc(*words, sizeof(Word) * (*numWords + 1));
    (*words)[*numWords].word = strdup(word);
    (*words)[*numWords].count = 1;
    (*numWords)++;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <file> <word>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char buffer[BUFFER_SIZE];
    char *token;
    Word *words = NULL;
    int numWords = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        toLower(buffer);
        token = strtok(buffer, " .,\n");
        while (token != NULL) {
            size_t len = strlen(token);
            if (len > MAX_WORD_LENGTH) {
                len = MAX_WORD_LENGTH;
                token[len] = '\0';
            }
            addWord(&words, token, &numWords);
            token = strtok(NULL, " .,\n");
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(Word), compareWords);

    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    for (int i = 0; i < numWords; i++) {
        free(words[i].word);
    }
    free(words);

    return 0;
}