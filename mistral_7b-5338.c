//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char word[WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void process_line(char *line) {
    int i, j, in_word = 0;
    char word[WORD_LENGTH];

    for (i = 0; line[i]; i++) {
        if (isalpha(line[i])) {
            if (!in_word) {
                in_word = 1;
                j = 0;
                while (isalpha(line[i])) {
                    word[j++] = tolower(line[i]);
                    i++;
                    if (j == WORD_LENGTH - 1) break;
                }
                word[j] = '\0';
                for (int k = 0; k < num_words; k++) {
                    if (strcmp(words[k].word, word) == 0) {
                        words[k].count++;
                        goto next_line;
                    }
                }
                num_words++;
                strcpy(words[num_words - 1].word, word);
                words[num_words - 1].count = 1;
            }
        } else if (in_word) {
            in_word = 0;
        }
    }

next_line: {};
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        process_line(line);
    }

    fclose(file);

    printf("\nWord count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}