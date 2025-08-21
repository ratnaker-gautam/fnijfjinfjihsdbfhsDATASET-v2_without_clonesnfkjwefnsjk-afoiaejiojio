//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void read_file(char *filename, Word *words) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    char ch;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            char word[MAX_WORD_LENGTH];
            int len = 0;
            while (isalpha(ch)) {
                word[len++] = tolower(ch);
                ch = fgetc(file);
            }
            word[len] = '\0';

            for (int i = 0; i < MAX_WORDS; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
        }
    }

    fclose(file);
}

void print_word_counts(Word *words) {
    printf("Word Counts:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    Word words[MAX_WORDS];
    memset(words, 0, sizeof(Word) * MAX_WORDS);

    read_file(argv[1], words);
    print_word_counts(words);

    return 0;
}