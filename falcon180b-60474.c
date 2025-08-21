//Falcon-180B DATASET v1.0 Category: Text processing ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int line_count = 0;
    int word_count = 0;
    int word_length;
    struct word_count word_array[MAX_WORD_COUNT];

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: file not found.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_count++;

        char *token = strtok(line, " ");
        while (token!= NULL) {
            word_count++;

            word_length = strlen(token);
            if (word_length > MAX_WORD_LENGTH) {
                printf("Error: word too long.\n");
                return 1;
            }

            strcpy(word_array[word_count - 1].word, token);
            word_array[word_count - 1].count = 1;

            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Total lines: %d\n", line_count);
    printf("Total words: %d\n", word_count);

    printf("Word count:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_array[i].word, word_array[i].count);
    }

    return 0;
}