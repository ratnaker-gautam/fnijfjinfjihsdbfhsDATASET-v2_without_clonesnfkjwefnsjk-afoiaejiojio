//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define WORD_SIZE 50

typedef struct Word {
    char str[WORD_SIZE];
    int count;
} Word;

bool is_delimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

int get_word_count(FILE *file) {
    int count = 0;
    char word[WORD_SIZE];
    bool is_first = true;

    while (fscanf(file, "%s%*c", word) != EOF) {
        if (is_first) {
            is_first = false;
            continue;
        }
        count++;
    }

    return count;
}

void load_words(FILE *file, Word words[MAX_WORDS]) {
    int word_count = get_word_count(file);
    int index = 0;

    rewind(file);

    while (fscanf(file, "%s%*c", words[index].str) != EOF) {
        for (int i = 0; i < index; i++) {
            if (strcmp(words[index].str, words[i].str) == 0) {
                words[index].count += getline(file, NULL, '\n') / (WORD_SIZE + 1);
                return;
            }
        }
        words[index++].count = 1;
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    Word words[MAX_WORDS];

    load_words(file, words);
    fclose(file);

    int max_index = 0;

    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > words[max_index].count) {
            max_index = i;
        }
    }

    printf("Word: %s\n", words[max_index].str);
    printf("Count: %d\n", words[max_index].count);

    return 0;
}