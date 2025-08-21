//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN + 1];
    int count;
} word_t;

int compare_words(const void *a, const void *b) {
    return strcmp(((word_t *)a)->word, ((word_t *)b)->word);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <dictionary file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    word_t words[MAX_WORDS];
    int num_words = 0;

    char line[MAX_WORD_LEN + 1];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *word = strtok(line, " \t\n");
        while (word != NULL) {
            if (isalpha(word[0])) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, " \t\n");
        }
    }

    fclose(fp);

    qsort(words, num_words, sizeof(word_t), compare_words);

    char input[MAX_WORD_LEN + 1];
    while (printf("Enter a word: "), fgets(input, sizeof(input), stdin) != NULL) {
        if (input[0] == '\n') {
            break;
        }

        input[strlen(input) - 1] = '\0';

        word_t *found_word = bsearch(input, words, num_words, sizeof(word_t), compare_words);

        if (found_word != NULL) {
            printf("%s is a valid word.\n", input);
        } else {
            printf("%s is not a valid word.\n", input);
        }
    }

    return 0;
}