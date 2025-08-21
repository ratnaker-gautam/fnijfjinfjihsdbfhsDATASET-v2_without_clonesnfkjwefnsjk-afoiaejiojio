//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_WORDS 512

typedef struct {
    char word[MAX_WORDS];
    int count;
} word_t;

void process_line(char *line, word_t words[]) {
    char *token = strtok(line, " ");
    int i = 0;

    while (token != NULL) {
        for (; i < MAX_WORDS && strcmp(words[i].word, token); i++);

        if (i == MAX_WORDS) {
            strcpy(words[i].word, token);
            words[i].count = 1;
            i++;
        }

        if (i < MAX_WORDS)
            words[i].count++;

        token = strtok(NULL, " ");
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE];
    word_t words[MAX_WORDS];
    int i = 0;

    if ((file = fopen("input.txt", "r")) == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), file)) {
        process_line(line, words);
    }

    fclose(file);

    printf("Word counts:\n");
    for (; i < MAX_WORDS; i++) {
        if (words[i].count > 0)
            printf("%s: %d\n", words[i].word, words[i].count);
    }

    return EXIT_SUCCESS;
}