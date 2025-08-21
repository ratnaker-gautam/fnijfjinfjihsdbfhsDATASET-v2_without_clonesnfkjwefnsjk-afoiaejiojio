//Gemma-7B DATASET v1.0 Category: Building a XML Parser ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Parser {
    char **buffer;
    int size;
    int pos;
    int line;
} Parser;

Parser *parser_init(int size) {
    Parser *p = malloc(sizeof(Parser));
    p->buffer = NULL;
    p->size = size;
    p->pos = 0;
    p->line = 1;
    return p;
}

void parser_free(Parser *p) {
    free(p->buffer);
    free(p);
}

void parser_add_char(Parser *p, char c) {
    if (p->buffer == NULL) {
        p->buffer = malloc(p->size);
    }
    p->buffer[p->pos++] = c;
    if (c == '\n') {
        p->line++;
    }
}

int parser_get_line(Parser *p) {
    return p->line;
}

int main() {
    Parser *p = parser_init(MAX_BUFFER_SIZE);
    parser_add_char(p, '<');
    parser_add_char(p, 'a');
    parser_add_char(p, 'b');
    parser_add_char(p, 'c');
    parser_add_char(p, '>');
    parser_add_char(p, '\n');
    parser_add_char(p, 'x');
    parser_add_char(p, 'y');
    parser_add_char(p, 'z');
    parser_add_char(p, '\n');

    printf("Line: %d\n", parser_get_line(p));

    parser_free(p);

    return 0;
}