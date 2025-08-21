//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 32

struct word {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

bool is_word(char *word) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return false;
        }
    }
    return true;
}

void add_word(struct word *word_list, char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word, word_list[i].word) == 0) {
            word_list[i].frequency++;
            return;
        }
    }
    strcpy(word_list[i].word, word);
    word_list[i].frequency = 1;
}

void sort_words(struct word *word_list) {
    int i, j;
    for (i = 0; i < MAX_WORDS - 1; i++) {
        for (j = i + 1; j < MAX_WORDS; j++) {
            if (word_list[j].frequency > word_list[i].frequency) {
                struct word temp = word_list[i];
                word_list[i] = word_list[j];
                word_list[j] = temp;
            }
        }
    }
}

void print_words(struct word *word_list) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_list[i].frequency > 0) {
            printf("%s: %d\n", word_list[i].word, word_list[i].frequency);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char word[MAX_WORD_LENGTH];
    struct word word_list[MAX_WORDS];
    int i, j, k;

    memset(word_list, 0, sizeof(word_list));

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    while (fscanf(file, "%s", word)!= EOF) {
        if (is_word(word)) {
            add_word(word_list, word);
        }
    }

    fclose(file);

    sort_words(word_list);

    printf("Word frequencies:\n");
    print_words(word_list);

    return 0;
}