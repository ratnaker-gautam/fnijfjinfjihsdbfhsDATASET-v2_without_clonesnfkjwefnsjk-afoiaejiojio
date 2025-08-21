//Falcon-180B DATASET v1.0 Category: Text processing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 10000
#define MAX_WORD_LENGTH 100

char *read_line(FILE *file) {
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, file))!= -1) {
        if (len >= MAX_LINE_LENGTH) {
            printf("Error: Line too long.\n");
            exit(1);
        }
    }

    return line;
}

char *read_word(char *line) {
    char *word = NULL;
    size_t len = 0;
    char *ptr = line;

    while (*ptr && isspace(*ptr)) {
        ptr++;
    }

    if (*ptr == '\0') {
        return NULL;
    }

    while (!isspace(*ptr)) {
        if (len >= MAX_WORD_LENGTH) {
            printf("Error: Word too long.\n");
            exit(1);
        }
        word = realloc(word, len + 1);
        word[len] = *ptr;
        len++;
        ptr++;
    }

    word[len] = '\0';
    return word;
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Cannot open file.\n");
        exit(1);
    }

    char *line = NULL;
    while ((line = read_line(file))!= NULL) {
        char *word = NULL;
        while ((word = read_word(line))!= NULL) {
            printf("%s\n", word);
        }
        free(line);
        line = NULL;
    }

    fclose(file);
    exit(0);
}