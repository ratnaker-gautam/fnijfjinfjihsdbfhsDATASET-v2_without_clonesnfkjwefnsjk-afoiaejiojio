//MISTRAL-7B DATASET v1.0 Category: HTML beautifier ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

typedef struct {
    int tab_level;
    int in_string;
} state_t;

void indent(state_t *state) {
    for (int i = 0; i < state->tab_level; i++) {
        putchar('\t');
    }
}

void process_line(char *line, state_t *state) {
    int length = strlen(line);
    int i;

    indent(state);

    for (i = 0; i < length; i++) {
        if (line[i] == '{') {
            state->tab_level++;
        } else if (line[i] == '}') {
            state->tab_level--;
        } else if (line[i] == '\"') {
            state->in_string = !state->in_string;
        } else {
            putchar(line[i]);
        }
    }

    putchar('\n');
}

int main(int argc, char **argv) {
    char line[MAX_LINE_LENGTH];
    state_t state = {.tab_level = 0, .in_string = 0};

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        process_line(line, &state);
    }

    fclose(file);

    return 0;
}