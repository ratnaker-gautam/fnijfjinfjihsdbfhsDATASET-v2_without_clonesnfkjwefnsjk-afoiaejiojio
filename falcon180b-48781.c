//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

void init_words(Word words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }
}

int find_word(Word words[], char word[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void add_word(Word words[], char word[]) {
    int index = find_word(words, word);
    if (index == -1) {
        strcpy(words[MAX_WORDS - 1].word, word);
        words[MAX_WORDS - 1].count = 1;
    } else {
        words[index].count++;
    }
}

void print_words(Word words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    Word words[MAX_WORDS];

    init_words(words);

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (strlen(token) > 0) {
                add_word(words, token);
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    print_words(words);

    return 0;
}