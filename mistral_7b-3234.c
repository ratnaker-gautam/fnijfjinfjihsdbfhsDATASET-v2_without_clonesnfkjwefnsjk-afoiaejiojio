//MISTRAL-7B DATASET v1.0 Category: Cat Language Translator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100
#define MAX_WORDS 100
#define MAX_CHAR 256

typedef struct {
    char word[MAX_WORDS][MAX_CHAR];
    int length[MAX_WORDS];
    int cat_translation[MAX_WORDS][MAX_CHAR];
} TranslationTable;

void initialize_table(TranslationTable *table) {
    int i, j;

    for (i = 0; i < MAX_WORDS; i++) {
        strcpy(table->word[i], "");
        table->length[i] = 0;

        for (j = 0; j < MAX_CHAR; j++) {
            table->cat_translation[i][j] = '\0';
        }
    }
}

void translate_word(TranslationTable *table, char *word) {
    int i, j, len;

    len = strlen(word);

    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(table->word[i], "") == 0 || strlen(table->word[i]) != len)
            continue;

        for (j = 0; j < len; j++) {
            if (tolower(word[j]) != tolower(table->word[i][j])) {
                strcpy(table->word[i], "");
                break;
            }
        }

        if (strlen(table->word[i]) == len) {
            for (j = 0; j < len; j++) {
                table->cat_translation[i][j] = 'F' + (j % 2);
            }
            break;
        }
    }
}

void print_translation(TranslationTable table, int num_words) {
    int i;

    printf("Translated words:\n");
    for (i = 0; i < num_words; i++) {
        if (strlen(table.word[i]) > 0) {
            printf("%s: ", table.word[i]);
            int j;
            for (j = 0; j < table.length[i]; j++) {
                printf("%c", table.cat_translation[i][j]);
            }
            printf("\n");
        }
    }
}

int main() {
    TranslationTable table;
    initialize_table(&table);

    char input[MAX_INPUT_SIZE];
    char *token, *words[MAX_INPUT_SIZE / MAX_WORDS + 1];
    int num_words = 0;

    printf("Enter CAT language input:\n");
    fgets(input, MAX_INPUT_SIZE, stdin);

    token = strtok(input, " ");
    while (token != NULL) {
        strcpy(words[num_words], token);
        num_words++;
        translate_word(&table, token);
        token = strtok(NULL, " ");
    }

    print_translation(table, num_words);

    return 0;
}