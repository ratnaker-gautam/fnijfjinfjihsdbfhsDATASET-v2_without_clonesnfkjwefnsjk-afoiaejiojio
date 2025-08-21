//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LEN 50

typedef struct Word {
    char str[WORD_LEN];
    int count;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void add_word(const char *word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i].str, word) == 0) {
            words[i].count++;
            return;
        }
    }

    if (num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(EXIT_FAILURE);
    }

    strcpy(words[num_words].str, word);
    words[num_words].count = 1;
    num_words++;
}

int main() {
    char line[1024];
    char *token;

    printf("Word Count Tool\n");

    while (fgets(line, sizeof(line), stdin) != NULL) {
        token = strtok(line, " ,.\n\t");
        while (token != NULL) {
            for (int i = 0; i < 256; i++) token[i] = tolower(token[i]);
            add_word(token);
            token = strtok(NULL, " ,.\n\t");
        }
    }

    printf("\nWord count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].str, words[i].count);
    }

    return 0;
}