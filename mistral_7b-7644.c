//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define TABLE_SIZE 10000

typedef struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int hash(char *str) {
    int hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % TABLE_SIZE;
}

void add_word(Word *table, char *word) {
    int index = hash(word);

    if (table[index].count == 0) {
        strcpy(table[index].word, word);
        table[index].count = 1;
    } else {
        table[index].count++;
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1024];
    char *token;
    Word table[TABLE_SIZE];

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        token = strtok(line, " \t\n\r.,;:!?()[]{}<>");
        while (token != NULL) {
            for (int i = 0; token[i]; i++)
                token[i] = tolower(token[i]);
            add_word(table, token);
            token = strtok(NULL, " \t\n\r.,;:!?()[]{}<>");
        }
    }

    fclose(file);

    printf("Word count:\n");

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i].count > 0)
            printf("%s: %d\n", table[i].word, table[i].count);
    }

    return 0;
}