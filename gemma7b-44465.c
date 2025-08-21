//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

typedef struct Node {
    char name[MAX];
    struct Node* next;
} Node;

void mapNetwork(Node* head) {
    Node* current = head;
    while (current) {
        printf("%s is connected to ", current->name);
        Node* next = current->next;
        while (next) {
            printf("%s, ", next->name);
            next = next->next;
        }
        printf("\n");
        current = current->next;
    }
}

int main() {
    Node* head = NULL;
    head = newNode("A");
    newNode("B", head);
    newNode("C", head);
    newNode("D", head);
    newNode("E", head);

    mapNetwork(head);

    return 0;
}

void newNode(char* name, Node* head) {
    Node* newNode = malloc(sizeof(Node));
    strcpy(newNode->name, name);
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
        head = newNode;
    }
}