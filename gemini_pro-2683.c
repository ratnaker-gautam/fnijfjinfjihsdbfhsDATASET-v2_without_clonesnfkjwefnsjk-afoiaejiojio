//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *email;
    struct node *next;
} node;

node *head = NULL;

void insert(char *email) {
    node *new_node = malloc(sizeof(node));
    new_node->email = malloc(strlen(email) + 1);
    strcpy(new_node->email, email);
    new_node->next = head;
    head = new_node;
}

void delete(char *email) {
    if (head == NULL) {
        return;
    }
    if (strcmp(head->email, email) == 0) {
        head = head->next;
        return;
    }
    node *prev = head;
    node *curr = head->next;
    while (curr != NULL) {
        if (strcmp(curr->email, email) == 0) {
            prev->next = curr->next;
            free(curr->email);
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void print_list() {
    node *curr = head;
    while (curr != NULL) {
        printf("%s\n", curr->email);
        curr = curr->next;
    }
}

int main() {
    insert("john@example.com");
    insert("mary@example.com");
    insert("bob@example.com");
    print_list();
    delete("mary@example.com");
    print_list();
    return 0;
}