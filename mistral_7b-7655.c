//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define TABLE_SIZE 10000

typedef struct {
    char *word;
    int count;
} Word;

bool is_english(char *word) {
    FILE *dictionary = fopen("dictionary.txt", "r");
    char line[1024];
    bool found = false;

    while (fgets(line, sizeof(line), dictionary) != NULL) {
        size_t len = strlen(line);
        if (len > strlen(word) || strcmp(line, word)) continue;
        if (strcasecmp(line, word) == 0) {
            found = true;
            break;
        }
    }

    fclose(dictionary);
    return found;
}

void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        if (isalpha(str[i])) str[i] = tolower(str[i]);
    }
}

int main() {
    FILE *file = fopen("text.txt", "r");
    Word table[TABLE_SIZE];
    char line[1024];
    char *token = NULL;
    int num_words = 0;

    if (!file) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        to_lower(line);
        char *token = strtok(line, " .,\n\t");

        while (token) {
            int index = 0;
            bool already_exists = false;

            for (; index < num_words; index++) {
                if (strcmp(table[index].word, token) == 0) {
                    already_exists = true;
                    table[index].count++;
                    break;
                }
            }

            if (!already_exists) {
                Word new_word = {(char *) malloc(strlen(token) + 1), 1};
                strcpy(new_word.word, token);

                if (!is_english(token)) {
                    free(new_word.word);
                    continue;
                }

                for (int i = num_words; i > index; i--) table[i] = table[i-1];
                table[index] = new_word;
                num_words++;
            }

            token = strtok(NULL, " .,\n\t");
        }
    }

    fclose(file);

    printf("Word frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", table[i].word, table[i].count);
        free(table[i].word);
    }

    return 0;
}