//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char data;
    struct Node* next;
} Node;

typedef struct Parser {
    FILE* file;
    Node* head;
    int line_num;
    char current_symbol;
    char previous_symbol;
} Parser;

Parser* parser_init(FILE* file) {
    Parser* parser = malloc(sizeof(Parser));
    parser->file = file;
    parser->head = NULL;
    parser->line_num = 1;
    parser->current_symbol = '\0';
    parser->previous_symbol = '\0';
    return parser;
}

void parser_parse(Parser* parser) {
    char symbol;
    while ((symbol = fgetc(parser->file)) != EOF) {
        parser->previous_symbol = parser->current_symbol;
        parser->current_symbol = symbol;
        switch (symbol) {
            case '(':
                parser_insert_node(parser, '(');
                break;
            case ')':
                parser_insert_node(parser, ')');
                break;
            case '{':
                parser_insert_node(parser, '{');
                break;
            case '}':
                parser_insert_node(parser, '}');
                break;
            case ';':
                parser_insert_node(parser, ';');
                break;
            default:
                break;
        }
    }
}

void parser_insert_node(Parser* parser, char symbol) {
    Node* node = malloc(sizeof(Node));
    node->data = symbol;
    node->next = parser->head;
    parser->head = node;
}

int main() {
    FILE* file = fopen("syntax.c", "r");
    Parser* parser = parser_init(file);
    parser_parse(parser);
    fclose(file);

    return 0;
}