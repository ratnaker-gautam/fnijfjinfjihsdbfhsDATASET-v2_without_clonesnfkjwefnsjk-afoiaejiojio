//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WORD_SIZE 256
#define TABLE_SIZE 10000

typedef struct Word {
    char word[WORD_SIZE];
    int count;
} Word;

Word table[TABLE_SIZE];
int tableIndex = 0;

void toLowerCase(char *str) {
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

void addWord(char *word) {
    int i;
    int found = 0;
    Word *w;

    toLowerCase(word);

    for (i = 0; i < tableIndex; i++) {
        if (strcmp(table[i].word, word) == 0) {
            found = 1;
            table[i].count++;
            break;
        }
    }

    if (!found) {
        if (tableIndex >= TABLE_SIZE) {
            fprintf(stderr, "Table size exceeded!\n");
            exit(1);
        }

        w = &table[tableIndex++];
        strcpy(w->word, word);
        w->count = 1;
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char buffer[WORD_SIZE];
    char *token;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(buffer, WORD_SIZE, fp) != NULL) {
        token = strtok(buffer, " \t\n");
        while (token != NULL) {
            addWord(token);
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(fp);

    printf("Unique words in file '%s':\n", argv[1]);
    for (int i = 0; i < tableIndex; i++) {
        printf("%s (%d occurrences)\n", table[i].word, table[i].count);
    }

    return 0;
}