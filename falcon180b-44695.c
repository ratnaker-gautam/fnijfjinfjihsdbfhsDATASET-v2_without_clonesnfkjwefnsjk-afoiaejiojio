//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 1024

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void read_file(FILE *file, char *filename, Word *words) {
    char line[MAX_WORD_LENGTH];
    char *token;
    Word *current_word = words;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (strlen(token) > 0) {
                if (current_word >= words + MAX_WORD_LENGTH) {
                    printf("Error: Too many words in file.\n");
                    exit(1);
                }
                strcpy(current_word->word, token);
                current_word->count = 1;
                current_word++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }
}

void print_word_counts(Word *words) {
    int i;

    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    Word words[MAX_WORD_LENGTH];

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    read_file(file, argv[1], words);
    fclose(file);

    print_word_counts(words);

    return 0;
}