//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WORD_SIZE 50
#define TABLE_SIZE 1000

typedef struct Word {
    char word[WORD_SIZE];
    int count;
} Word;

void toLower(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int hashFunction(char *word) {
    int hash = 5381;
    int c;

    for (int i = 0; word[i] != '\0'; i++) {
        c = word[i];
        hash = ((hash << 5) + hash) + c;
    }

    return hash % TABLE_SIZE;
}

void insertWord(Word table[][TABLE_SIZE], char *word) {
    int index = hashFunction(word);
    Word *newWord = (Word *)malloc(sizeof(Word));

    strcpy(newWord->word, word);
    newWord->count = 1;

    if (table[0][index].count == 0) {
        table[0][index] = *newWord;
    } else {
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (strcmp(table[0][i].word, word) == 0) {
                table[0][i].count++;
                free(newWord);
                return;
            }
        }

        for (int j = 0; j < TABLE_SIZE; j++) {
            if (table[0][j].count == 0) {
                table[0][j] = *newWord;
                break;
            }
        }
    }
}

void printTable(Word table[][TABLE_SIZE]) {
    printf("WORD FREQUENCY TABLE:\n");

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[0][i].count > 0) {
            printf("%s : %d\n", table[0][i].word, table[0][i].count);
        }
    }
}

int main() {
    Word table[1][TABLE_SIZE] = {0};
    char line[1024] = {0};
    char *token = NULL;

    FILE *file = fopen("shocked.txt", "r");

    if (file == NULL) {
        printf("ERROR: Unable to open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        toLower(line);
        token = strtok(line, " \t\n\r.,;:!?");

        while (token != NULL) {
            if (strlen(token) > WORD_SIZE) {
                printf("SHocked! Word too long: %s\n", token);
            } else {
                insertWord(table, token);
            }
            token = strtok(NULL, " \t\n\r.,;:!?");
        }
    }

    printTable(table);

    fclose(file);

    return 0;
}