//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 10000
#define WORD_SIZE 50

typedef struct Word {
    char word[WORD_SIZE];
    int count;
} Word;

void print_word(const Word* word) {
    printf("%s: %d\n", word->word, word->count);
}

void add_word(Word words[][MAX_WORDS], const char* word) {
    for (int i = 0; i < MAX_WORDS; ++i) {
        if (strcmp(words[0][i].word, word) == 0) {
            ++words[0][i].count;
            return;
        }
    }

    for (int i = 0; i < MAX_WORDS; ++i) {
        if (words[0][i].count == 0) {
            strcpy(words[0][i].word, word);
            words[0][i].count = 1;
            return;
        }
    }

    Word new_word;
    strcpy(new_word.word, word);
    new_word.count = 1;

    for (int i = 0; i < MAX_WORDS; ++i) {
        if (words[0][i].count < new_word.count) {
            for (int j = MAX_WORDS; j > i; --j) {
                words[j][0] = words[j - 1][0];
            }
            words[i][0] = new_word;
            break;
        }
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    Word words[MAX_WORDS][MAX_WORDS];

    char buffer[1024];
    int line_number = 1;

    while (fgets(buffer, sizeof(buffer), file)) {
        char* token = strtok(buffer, " \t\n\r.,;:!");
        while (token != NULL) {
            add_word(words, token);
            token = strtok(NULL, " \t\n\r.,;:!");
        }
        ++line_number;
    }

    fclose(file);

    printf("\nWord count for line %d:\n", line_number);

    for (int i = 0; i < MAX_WORDS; ++i) {
        if (words[0][i].count > 0) {
            print_word(&words[0][i]);
        }
    }

    return 0;
}