//MISTRAL-7B DATASET v1.0 Category: Data mining ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>

#define MAX_LINE 1024
#define NUM_WORDS 100000
#define HASH_SIZE 100003

typedef struct {
    char word[MAX_LINE];
    int count;
} hash_table;

hash_table *table;

int hash_func(char *str) {
    int hash = 0, i;
    for (i = 0; str[i] != '\0'; i++)
        hash += (int)str[i] * pow((float)31, (float)(i + 1) / (float)(strlen(str) + 1));
    return abs(hash % HASH_SIZE);
}

void load_data(char *filename) {
    FILE *fp;
    char line[MAX_LINE], *token;
    int i;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Cannot open file %s\n", filename);
        exit(1);
    }

    table = (hash_table *)calloc(HASH_SIZE, sizeof(hash_table));

    while (fgets(line, MAX_LINE, fp)) {
        token = strtok(line, " ");
        if (token != NULL) {
            i = hash_func(token);
            strcpy(table[i].word, token);
            table[i].count = 1;
        }
    }

    fclose(fp);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    load_data(argv[1]);

    int query;
    char query_word[MAX_LINE];

    while (1) {
        printf("Enter a word to search (0 to quit): ");
        scanf("%s", query_word);

        if (strcmp(query_word, "0") == 0)
            break;

        query = hash_func(query_word);

        if (table[query].count > 0 && strcmp(table[query].word, query_word) == 0) {
            printf("The word '%s' appears %d times in the file.\n", query_word, table[query].count);
        } else {
            printf("The word '%s' not found in the file.\n", query_word);
        }
    }

    free(table);

    return 0;
}