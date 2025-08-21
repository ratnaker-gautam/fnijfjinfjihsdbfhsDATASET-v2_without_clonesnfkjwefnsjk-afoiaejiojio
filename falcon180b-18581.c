//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct word_t {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

void read_file(FILE *file, Word words[MAX_WORDS]) {
    char line[MAX_WORD_LENGTH + 1];
    char *word;
    int i = 0;

    while (fgets(line, sizeof(line), file)) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: Too many words in the file.\n");
                exit(1);
            }
            strcpy(words[i].word, word);
            words[i].frequency = 1;
            i++;
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void count_words(Word words[MAX_WORDS], int num_words) {
    for (int i = 0; i < num_words; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (strcmp(words[i].word, words[j].word) == 0) {
                words[j].frequency = 0;
            }
        }
    }
}

void translate_words(Word words[MAX_WORDS], int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (words[i].frequency == 1) {
            printf("%s -> %s\n", words[i].word, words[i].word);
        } else {
            printf("%s -> %s\n", words[i].word, "unknown");
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    Word words[MAX_WORDS];
    read_file(file, words);
    fclose(file);

    count_words(words, MAX_WORDS);
    translate_words(words, MAX_WORDS);

    return 0;
}