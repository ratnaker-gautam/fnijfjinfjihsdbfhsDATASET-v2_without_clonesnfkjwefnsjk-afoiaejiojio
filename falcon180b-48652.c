//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 20
#define MAX_LINE_SIZE 1000

struct word_t {
    char word[MAX_WORD_SIZE];
    int frequency;
};

int word_compare(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    int line_count = 0;
    int word_count = 0;
    struct word_t *word_table = NULL;
    int table_size = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        line_count++;
        char *word_start = strtok(line, " \t\n\r\f\v\b");
        while (word_start!= NULL) {
            strcpy(word, word_start);
            word[strcspn(word, " \t\n\r\f\v\b")] = '\0';
            int word_length = strlen(word);
            if (word_length > MAX_WORD_SIZE) {
                word_length = MAX_WORD_SIZE;
            }
            if (word_table == NULL) {
                word_table = malloc(sizeof(struct word_t));
                table_size = 1;
            } else if (table_size == MAX_LINE_SIZE) {
                printf("Error: word table is full\n");
                return 1;
            } else {
                word_table = realloc(word_table, sizeof(struct word_t) * ++table_size);
            }
            strcpy(word_table[table_size - 1].word, word);
            word_table[table_size - 1].frequency = 1;
            word_count++;
            word_start = strtok(NULL, " \t\n\r\f\v\b");
        }
    }

    qsort(word_table, table_size, sizeof(struct word_t), word_compare);

    printf("Total words: %d\n", word_count);
    printf("Total lines: %d\n", line_count);
    printf("Top 10 most frequent words:\n");
    for (int i = 0; i < 10 && i < table_size; i++) {
        printf("%s: %d\n", word_table[i].word, word_table[i].frequency);
    }

    free(word_table);
    fclose(file);

    return 0;
}