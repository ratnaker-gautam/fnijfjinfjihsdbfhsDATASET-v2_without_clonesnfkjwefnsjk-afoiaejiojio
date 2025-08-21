//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IDENTIFIER_LENGTH 20

typedef struct Node {
    char *identifier;
    struct Node *next;
} Node;

Node *parse_c_syntax(char *source) {
    Node *head = NULL;
    char *current_position = source;
    char *identifier = NULL;

    while (current_position < source + strlen(source)) {
        // Identify an identifier
        if (*current_position >= 'a' && *current_position <= 'z') {
            identifier = malloc(MAX_IDENTIFIER_LENGTH);
            identifier[0] = *current_position;
            identifier[1] = '\0';

            // Create a new node
            Node *new_node = malloc(sizeof(Node));
            new_node->identifier = identifier;
            new_node->next = NULL;

            // Add the new node to the head
            if (head == NULL) {
                head = new_node;
            } else {
                head->next = new_node;
                head = new_node;
            }
        }

        // Move to the next position
        current_position++;
    }

    return head;
}

int main() {
    char *source = "int main() { printf(\"Hello, world!\"); }";
    Node *head = parse_c_syntax(source);

    // Print the identifiers
    while (head) {
        printf("%s\n", head->identifier);
        head = head->next;
    }

    return 0;
}