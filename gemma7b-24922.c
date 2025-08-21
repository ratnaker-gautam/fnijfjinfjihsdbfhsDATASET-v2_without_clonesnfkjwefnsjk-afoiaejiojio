//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char data;
    struct Node* next;
} Node;

typedef struct Parser {
    char* input;
    Node* head;
} Parser;

Parser* parser_init(char* input) {
    Parser* parser = (Parser*)malloc(sizeof(Parser));
    parser->input = input;
    parser->head = NULL;
    return parser;
}

void parser_parse(Parser* parser) {
    char* current_word = NULL;
    int i = 0;

    while (i < strlen(parser->input)) {
        char character = parser->input[i];

        if (character >= 'a' && character <= 'z') {
            if (current_word == NULL) {
                current_word = (char*)malloc(10);
            }
            current_word[0] = character;
            current_word[1] = '\0';
            parser_add_node(parser, current_word);
        } else if (current_word) {
            parser_add_node(parser, current_word);
            current_word = NULL;
        }

        i++;
    }

    if (current_word) {
        parser_add_node(parser, current_word);
    }
}

void parser_add_node(Parser* parser, char* word) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->data = word[0];
    node->next = parser->head;
    parser->head = node;
}

int main() {
    char* input = "This is a sentence with several words.";
    Parser* parser = parser_init(input);
    parser_parse(parser);

    Node* current_node = parser->head;
    while (current_node) {
        printf("%s ", current_node->data);
        current_node = current_node->next;
    }

    printf("\n");

    return 0;
}