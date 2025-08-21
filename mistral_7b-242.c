//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int char_count;
    int word_count;
} Counter;

void process_line(char *line, Counter *counter) {
    int length = strlen(line);
    int i;
    bool in_word = false;

    for (i = 0; i < length; i++) {
        char c = line[i];

        if (isspace(c)) {
            if (in_word) {
                counter->word_count++;
                in_word = false;
            }
            continue;
        }

        if (isalpha(c) || c == '\'' || c == '\'' || c == '\'' || c == '\'') {
            if (!in_word) {
                counter->word_count++;
                in_word = true;
            }

            if (c == '\'') {
                counter->char_count++;
                continue;
            }

            counter->char_count++;
        }
    }

    if (in_word) {
        counter->word_count++;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    Counter counter = {0, 0};
    char line[1024];

    while (fgets(line, sizeof(line), file) != NULL) {
        process_line(line, &counter);
    }

    fclose(file);

    printf("Character count: %d\n", counter.char_count);
    printf("Word count: %d\n", counter.word_count);

    return 0;
}