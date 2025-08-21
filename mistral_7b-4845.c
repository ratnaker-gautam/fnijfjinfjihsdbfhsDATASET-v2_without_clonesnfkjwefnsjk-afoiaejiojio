//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define TABLE_SIZE 10000

typedef struct Word {
    char word[MAX_WORD_LENGTH + 1];
    int count;
} Word;

bool is_alphanumeric(char c) {
    return (isalpha(c) || isdigit(c) || c == '_');
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    Word table[TABLE_SIZE];

    for (int i = 0; i < TABLE_SIZE; i++) {
        strcpy(table[i].word, "");
        table[i].count = 0;
    }

    char word[MAX_WORD_LENGTH + 1];
    char current_char;
    bool in_word = false;

    while ((current_char = fgetc(file)) != EOF) {
        if (is_alphanumeric(current_char)) {
            if (!in_word) {
                in_word = true;
                int index = 0;
                for (; index < TABLE_SIZE; index++) {
                    if (strcasecmp(table[index].word, "") == 0) {
                        strcpy(table[index].word, word);
                        break;
                    }
                    if (strcasecmp(table[index].word, word) == 0) {
                        table[index].count++;
                        in_word = false;
                        break;
                    }
                }

                if (index == TABLE_SIZE) {
                    for (int j = 0; j < TABLE_SIZE; j++) {
                        if (table[j].count == 0) {
                            strcpy(table[j].word, word);
                            table[j].count = 1;
                            in_word = false;
                            break;
                        }
                    }
                }
            }
            word[0] = tolower(current_char);
            int i = 0;
            for (; is_alphanumeric(word[i]); i++) {
                word[i + 1] = '\0';
                word[i] = tolower(word[i]);
                word[i + 1] = '_' + (i >= 1 && is_alphanumeric(word[i - 1]) ? 0 : 1);
            }
        } else if (in_word) {
            in_word = false;
        }
    }

    fclose(file);

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i].count > 0) {
            printf("%s: %d\n", table[i].word, table[i].count);
        }
    }

    return 0;
}