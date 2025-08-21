//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Node structure for linked list
typedef struct node {
    char *data;
    struct node *next;
} Node;

// Function prototypes
void print_html(Node *head);
void add_node(Node **head, char *data);

// Main function
int main() {
    Node *head = NULL;

    // Read input file
    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Parse input file
    char line[1024];
    while (fgets(line, sizeof(line), input_file)!= NULL) {
        char *token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (strcasecmp(token, "<") == 0) {
                add_node(&head, "<");
            } else if (strcasecmp(token, ">") == 0) {
                add_node(&head, ">");
            } else if (strcasecmp(token, "&") == 0) {
                add_node(&head, "&amp;");
            } else if (strcasecmp(token, "\"") == 0) {
                add_node(&head, "&quot;");
            } else if (strcasecmp(token, "'") == 0) {
                add_node(&head, "&apos;");
            } else if (strcasecmp(token, "/") == 0) {
                add_node(&head, "</");
            } else {
                add_node(&head, token);
            }
            token = strtok(NULL, " \t\r\n");
        }
    }

    // Print HTML output
    print_html(head);

    // Free memory
    while (head!= NULL) {
        Node *temp = head;
        head = head->next;
        free(temp->data);
        free(temp);
    }

    return 0;
}

// Print HTML function
void print_html(Node *head) {
    while (head!= NULL) {
        printf("%s", head->data);
        head = head->next;
    }
}

// Add node function
void add_node(Node **head, char *data) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->data = strdup(data);
    new_node->next = *head;
    *head = new_node;
}