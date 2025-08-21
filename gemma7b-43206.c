//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char data;
    struct Node* next;
} Node;

typedef struct Parser {
    Node* head;
    FILE* file;
    char buffer[MAX_BUFFER_SIZE];
    int buffer_size;
    int current_position;
} Parser;

Parser* parser_init(FILE* file) {
    Parser* parser = malloc(sizeof(Parser));
    parser->head = NULL;
    parser->file = file;
    parser->buffer_size = MAX_BUFFER_SIZE;
    parser->current_position = 0;

    return parser;
}

void parser_parse(Parser* parser) {
    char* token = NULL;
    char current_char = '\0';

    while (!parser->head && fgets(parser->buffer, parser->buffer_size, parser->file) != NULL) {
        parser->current_position = 0;

        for (int i = 0; parser->buffer[i] != '\0'; i++) {
            current_char = parser->buffer[i];

            if (current_char == ' ' || current_char == '\n' || current_char == '\t') {
                token = malloc(sizeof(char) * (parser->current_position + 1));

                memcpy(token, parser->buffer, parser->current_position);
                token[parser->current_position] = '\0';

                parser_insert_node(parser, token);
                parser->current_position = i + 1;
            }
        }

        parser->current_position = parser->buffer_size - 1;
    }
}

void parser_insert_node(Parser* parser, char* token) {
    Node* new_node = malloc(sizeof(Node));
    new_node->data = token[0];
    new_node->next = NULL;

    if (parser->head == NULL) {
        parser->head = new_node;
    } else {
        Node* current_node = parser->head;

        while (current_node->next) {
            current_node = current_node->next;
        }

        current_node->next = new_node;
    }
}

void parser_print_nodes(Parser* parser) {
    Node* current_node = parser->head;

    while (current_node) {
        printf("%c ", current_node->data);
        current_node = current_node->next;
    }

    printf("\n");
}

int main() {
    FILE* file = fopen("syntax.c", "r");
    Parser* parser = parser_init(file);
    parser_parse(parser);
    parser_print_nodes(parser);

    fclose(file);
    return 0;
}