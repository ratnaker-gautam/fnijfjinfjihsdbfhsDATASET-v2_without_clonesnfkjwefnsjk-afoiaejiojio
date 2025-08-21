//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Word {
    char* word;
    int count;
} Word;

void toLowerCase(char* str) {
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        str[i] = tolower(str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\t' || c == '\n');
}

Word* addWord(Word* words, char* word) {
    for (int i = 0; i < 10; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return words;
        }
    }

    Word newWord;
    newWord.word = malloc(strlen(word) + 1);
    strcpy(newWord.word, word);
    newWord.count = 1;

    Word* newWords = (Word*)realloc(words, sizeof(Word) * (11));
    newWords[10] = newWord;

    return newWords;
}

int main() {
    Word* words = (Word*)calloc(1, sizeof(Word));

    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        toLowerCase(line);
        char* token = strtok(line, " \t\n");
        while (token != NULL) {
            if (token[0] != '\0') {
                words = addWord(words, token);
            }
            token = strtok(NULL, " \t\n");
        }
    }

    for (int i = 0; i < 10; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    for (int i = 0; i < 10; i++) {
        free(words[i].word);
    }
    free(words);

    return 0;
}