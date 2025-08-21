//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_SIZE 50

typedef struct word {
    char str[WORD_SIZE];
    int count;
} word_t;

word_t words[MAX_WORDS];
int num_words;

void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int find_word_index(char *word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i].str, word) == 0) {
            return i;
        }
    }
    return -1;
}

void add_word(char *word) {
    to_lower(word);
    int index = find_word_index(word);
    if (index >= 0) {
        words[index].count++;
    } else {
        strcpy(words[num_words].str, word);
        words[num_words++].count = 1;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    char word[WORD_SIZE];
    while (fscanf(fp, "%s%*[^\n]", word) != EOF) {
        add_word(word);
    }

    fclose(fp);

    printf("\nWord frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].str, words[i].count);
    }

    return 0;
}