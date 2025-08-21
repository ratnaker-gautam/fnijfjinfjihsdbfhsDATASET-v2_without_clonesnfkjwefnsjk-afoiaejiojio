//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char *token;
    struct Node *next;
} Node;

Node *create_node(const char *token) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->token = strdup(token);
    new_node->next = NULL;
    return new_node;
}

void append(Node **head, const char *token) {
    Node *new_node = create_node(token);
    if (*head == NULL) {
        *head = new_node;
    } else {
        Node *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void print_tokens(Node *head) {
    Node *current = head;
    while (current != NULL) {
        printf("%s\n", current->token);
        current = current->next;
    }
}

void free_tokens(Node *head) {
    Node *current = head;
    while (current != NULL) {
        Node *next = current->next;
        free(current->token);
        free(current);
        current = next;
    }
}

int is_valid_identifier(char *str) {
    if (!str || !isalpha(str[0])) return 0;
    for (int i = 1; str[i] != '\0'; i++) {
        if (!isalnum(str[i]) && str[i] != '_') return 0;
    }
    return 1;
}

int main() {
    char input[1024];
    Node *tokens = NULL;

    printf("Enter a C Code snippet (end with 'exit'):\n");
    
    while (1) {
        fgets(input, sizeof(input), stdin);
        if (strcmp(input, "exit\n") == 0) break;

        char *token = strtok(input, " \n\t");
        while (token != NULL) {
            if (is_valid_identifier(token)) {
                append(&tokens, token);
            }
            token = strtok(NULL, " \n\t");
        }
    }

    printf("\nExtracted valid identifiers:\n");
    print_tokens(tokens);
    
    free_tokens(tokens);
    return 0;
}