//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int myStrcmp(char *str1, char *str2) {
    int i = 0;

    while (str1[i] && str1[i] == str2[i]) {
        i++;
    }

    return str1[i] - str2[i];
}

void addWord(Word words[], char *word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (myStrcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    strcpy(words[MAX_WORDS - 1].word, word);
    words[MAX_WORDS - 1].count = 1;
}

int main() {
    FILE *file;
    Word words[MAX_WORDS];
    char line[1024], word[WORD_LENGTH];
    int numWords = 0;

    file = fopen("input.txt", "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        toLowerCase(line);
        char *token = strtok(line, " ,.\n");
        while (token) {
            sscanf(token, "%s", word);
            addWord(words, word);
            token = strtok(NULL, " ,.\n");
        }
    }

    fclose(file);

    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}