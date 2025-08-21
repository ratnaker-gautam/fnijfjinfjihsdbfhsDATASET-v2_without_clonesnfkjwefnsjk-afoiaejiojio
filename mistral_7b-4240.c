//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#define MAX_WORDS 10000
#define WORD_LENGTH 50
typedef struct Word {
    char word[WORD_LENGTH];
    int count;
} Word;
Word wordList[MAX_WORDS];
int main(int argc, char *argv[]) {
    int i, j, wordIndex = 0;
    char line[1024], word[WORD_LENGTH];
    FILE *file = argc > 1 ? fopen(argv[1], "r") : stdin;
    if (file == NULL) {
        printf("Error opening file. Using standard input instead.\n");
        while (fgets(line, sizeof(line), stdin) != NULL) {
            processWords(line);
        }
    } else {
        while (fgets(line, sizeof(line), file) != NULL) {
            processWords(line);
        }
        fclose(file);
    }
    printf("\nWord Count Report:\n");
    for (i = 0; i < wordIndex; i++) {
        printf("%s : %d\n", wordList[i].word, wordList[i].count);
    }
    return 0;
}
void processWords(char *line) {
    char *token;
    int wordIndex = 0;
    token = strtok(line, " ,.-'\"!?()\\[]{}<>:;");
    while (token != NULL) {
        if (wordIndex >= MAX_WORDS) {
            printf("Error: too many words.\n");
            exit(1);
        }
        strcpy(wordList[wordIndex].word, token);
        for (int i = 0; i < wordIndex; i++) {
            if (strcmp(wordList[i].word, wordList[wordIndex].word) == 0) {
                wordList[i].count++;
                goto next_word;
            }
        }
        wordList[wordIndex].count = 1;
        wordIndex++;
next_word:
        token = strtok(NULL, " ,.-'\"!?()\\[]{}<>:;");
    }
}