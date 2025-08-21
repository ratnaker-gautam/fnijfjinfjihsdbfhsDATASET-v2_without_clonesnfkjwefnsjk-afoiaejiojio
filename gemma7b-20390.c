//Gemma-7B DATASET v1.0 Category: System administration ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 256

typedef struct Node {
    char name[256];
    struct Node* next;
} Node;

Node* insert_node(Node* head, char* name) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->name, name);
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }

    return head;
}

int main() {
    Node* head = NULL;

    char cmd[MAX_CMD_LEN];
    char* cmd_ptr;
    char* name;

    printf("Enter command: ");
    fgets(cmd, MAX_CMD_LEN, stdin);

    cmd_ptr = strtok(cmd, " ");
    name = strtok(NULL, " ");

    while (cmd_ptr) {
        if (strcmp(cmd_ptr, "insert") == 0) {
            insert_node(head, name);
        }

        cmd_ptr = strtok(NULL, " ");
        name = strtok(NULL, " ");
    }

    printf("List of nodes:");
    for (Node* current = head; current; current = current->next) {
        printf(" - %s", current->name);
    }

    return 0;
}