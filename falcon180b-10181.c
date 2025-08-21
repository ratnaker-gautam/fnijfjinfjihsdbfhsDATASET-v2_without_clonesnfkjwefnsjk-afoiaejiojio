//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

typedef struct {
    char *word;
    int count;
} WordCount;

void read_file(char *filename, WordCount *word_count_table) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    int i;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    for (i = 0; i < 256; i++) {
        word_count_table[i].word = (char *) malloc(MAX_WORD_SIZE * sizeof(char));
        word_count_table[i].count = 0;
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            int j = 0;
            while (word[j]!= '\0') {
                if (isalpha(word[j])) {
                    word[j] = tolower(word[j]);
                }
                j++;
            }
            int index = word[0] - 'a';
            word_count_table[index].count++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

void print_word_count(WordCount *word_count_table) {
    int i;

    for (i = 0; i < 256; i++) {
        if (word_count_table[i].count > 0) {
            printf("%c: %d\n", i + 'a', word_count_table[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    WordCount word_count_table[256];
    read_file(argv[1], word_count_table);
    print_word_count(word_count_table);

    return 0;
}