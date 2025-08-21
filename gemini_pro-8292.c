//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *data;
    struct node *next;
} node;

node *create_node(char *data) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->data = strdup(data);
    new_node->next = NULL;
    return new_node;
}

void append_node(node **head, node *new_node) {
    if (*head == NULL) {
        *head = new_node;
    } else {
        node *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void print_list(node *head) {
    node *current = head;
    while (current != NULL) {
        printf("%s\n", current->data);
        current = current->next;
    }
}

void free_list(node *head) {
    node *current = head;
    while (current != NULL) {
        node *next = current->next;
        free(current->data);
        free(current);
        current = next;
    }
}

int main() {
    node *head = NULL;
    char *input = "<html>\n<head>\n<title>My Website</title>\n</head>\n<body>\n<h1>Welcome to My Website</h1>\n</body>\n</html>";

    char *token = strtok(input, "<>");
    while (token != NULL) {
        node *new_node = create_node(token);
        append_node(&head, new_node);
        token = strtok(NULL, "<>");
    }

    print_list(head);
    free_list(head);

    return 0;
}