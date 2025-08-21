//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    char data;
    struct Node* next;
} Node;

Node* parse_expression(char* expression) {
    Node* head = NULL;
    Node* tail = NULL;

    // Tokenize the expression
    char* token = strtok(expression, "()+-*/");

    // Iterate over the tokens
    while (token) {
        Node* new_node = malloc(sizeof(Node));
        new_node->data = token[0];
        new_node->next = NULL;

        if (head == NULL) {
            head = new_node;
            tail = new_node;
        } else {
            tail->next = new_node;
            tail = new_node;
        }

        token = strtok(NULL, "()+-*/");
    }

    return head;
}

int main() {
    char* expression = "((2+3) - 4) * 5";
    Node* head = parse_expression(expression);

    // Print the parsed expression
    for (Node* node = head; node; node = node->next) {
        printf("%c ", node->data);
    }

    printf("\n");

    return 0;
}