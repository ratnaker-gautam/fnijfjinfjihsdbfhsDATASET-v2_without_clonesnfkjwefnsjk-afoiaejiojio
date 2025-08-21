//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void add_word(Word *words, int num_words, char *word) {
    int i;

    for (i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }

    if (num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words exceeded\n");
        exit(1);
    }

    strcpy(words[num_words].word, word);
    words[num_words].count = 1;
    num_words++;
}

void print_words(Word *words, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int num_words = 0;
    int i = 0;

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            if (strlen(token) > MAX_WORD_LENGTH) {
                printf("Error: Word too long\n");
                fclose(file);
                return 1;
            }

            strcpy(word, token);
            add_word(words, num_words, word);

            token = strtok(NULL, ",.?!;:");
        }
    }

    print_words(words, num_words);

    fclose(file);

    return 0;
}