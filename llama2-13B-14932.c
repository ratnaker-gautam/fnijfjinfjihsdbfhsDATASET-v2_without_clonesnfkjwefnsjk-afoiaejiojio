//LLAMA2-13B DATASET v1.0 Category: Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define POEM_LENGTH 20
#define WORDS_PER_LINE 5

typedef struct {
    char *word;
    int frequency;
} word_t;

word_t words[100];
int word_count = 0;

void add_word(char *word) {
    int i = 0;
    for (i = 0; i < word_count; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].frequency++;
            break;
        }
    }
    if (i == word_count) {
        words[word_count].word = word;
        words[word_count].frequency = 1;
        word_count++;
    }
}

void generate_poem() {
    int i = 0;
    int j = 0;
    char *line = NULL;
    char *word = NULL;
    int line_length = 0;

    srand(time(NULL));

    for (i = 0; i < word_count; i++) {
        word = words[i].word;
        line_length = 0;

        while (line_length < POEM_LENGTH - 1 && j < WORDS_PER_LINE) {
            if (rand() % 2 == 0) {
                line_length++;
                j++;
                continue;
            }
            word = words[i].word;
            line_length = 0;
        }

        if (j == WORDS_PER_LINE) {
            line = malloc(line_length + 1);
            strcpy(line, word);
            line[line_length] = '\0';
            printf("%s\n", line);
            free(line);
            j = 0;
        }
    }
}

int main() {
    char *line = NULL;

    while (1) {
        generate_poem();
        getchar();
    }

    return 0;
}