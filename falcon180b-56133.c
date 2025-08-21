//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void read_file(const char *filename, Word *words, int *num_words) {
    FILE *file = fopen(filename, "r");
    char line[1000];
    char *token;

    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    *num_words = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            Word *word = &words[*num_words];

            if (*num_words >= MAX_WORDS) {
                printf("Error: too many words\n");
                exit(1);
            }

            strcpy(word->word, token);
            word->count = 1;

            (*num_words)++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

void print_word_counts(Word *words, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    Word words[MAX_WORDS];
    int num_words;

    read_file("example.txt", words, &num_words);
    print_word_counts(words, num_words);

    return 0;
}