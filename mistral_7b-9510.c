//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#define MAX_WORDS 10000
#define WORD_LENGTH 50

struct Word {
    char word[WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <text file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    struct Word words[MAX_WORDS];
    int num_words = 0;
    char word[WORD_LENGTH];
    bool in_word = false;

    while (fscanf(file, " %s%*[^\n]", word) != EOF) {
        if (num_words >= MAX_WORDS) {
            fprintf(stderr, "Max number of words reached\n");
            fclose(file);
            return 1;
        }

        for (int i = 0; i < num_words; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                in_word = true;
                break;
            }
        }

        if (!in_word) {
            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;
        }
        in_word = false;
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}