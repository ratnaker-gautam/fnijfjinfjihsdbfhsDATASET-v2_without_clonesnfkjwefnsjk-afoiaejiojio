//MISTRAL-7B DATASET v1.0 Category: Cat Language Translator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define MAX_WORD_SIZE 50
#define MAX_TABLE_SIZE 100

typedef struct {
    char word[MAX_WORD_SIZE];
    char translation[MAX_WORD_SIZE];
} WordTranslation;

void translate(WordTranslation table[], char input[MAX_INPUT_SIZE], int size) {
    char word[MAX_WORD_SIZE];
    char *token;
    int i;

    for (i = 0; i < size; i++) {
        strcpy(word, table[i].word);
        for (token = strtok(input, " "); token != NULL; token = strtok(NULL, " ")) {
            if (strcmp(token, word) == 0) {
                printf("%s: %s\n", word, table[i].translation);
                break;
            }
        }
    }
}

int main() {
    WordTranslation catLanguageTable[MAX_TABLE_SIZE] = {
        {"meow", "miaow"},
        {"whiskers", "vibrissae"},
        {"purr", "rumble"},
        {"kitten", "juvenen"},
        {"paw", "paddy"},
        {"scratch", "sharpen claws"},
        {"claws", "ungui"},
        {"tail", "cauda"},
        {"whisker pads", "vibrissal pads"},
        {"hiss", "sibilate"},
        {"roar", "thunder growl"},
        {"fur", "pilus"},
        {"pounce", "leap"},
        {"groom", "clean self"},
        {"lick", "tongue bath"},
        {"meow loudly", "miaow loudly"},
        {"rub against leg", "mark territory"},
        {"follow", "accompany"},
        {"curl up", "coil"},
        {"sleep", "slumber"},
    };

    char input[MAX_INPUT_SIZE];
    int size = sizeof(catLanguageTable) / sizeof(catLanguageTable[0]);

    printf("Enter a phrase in CAT language: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    input[strcspn(input, "\n")] = '\0';

    translate(catLanguageTable, input, size);

    return 0;
}