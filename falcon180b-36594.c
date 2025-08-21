//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *input_file;
    char line[1024];
    char *word;
    int word_count = 0;
    struct word_count *word_table = malloc(MAX_WORDS * sizeof(struct word_count));
    memset(word_table, 0, MAX_WORDS * sizeof(struct word_count));

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        word = strtok(line, " \t\r\n\f\v,.?!:;\"'()[]{}<>");
        while (word!= NULL) {
            word_count++;
            if (word_count >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }
            strcpy(word_table[word_count].word, word);
            word_table[word_count].count = 1;
            word = strtok(NULL, " \t\r\n\f\v,.?!:;\"'()[]{}<>");
        }
    }

    fclose(input_file);

    qsort(word_table, word_count, sizeof(struct word_count), compare_words);

    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_table[i].word, word_table[i].count);
    }

    free(word_table);
    return 0;
}