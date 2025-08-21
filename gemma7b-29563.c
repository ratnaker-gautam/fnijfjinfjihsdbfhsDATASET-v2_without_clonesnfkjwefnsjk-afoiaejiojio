//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>

#define NUM_HOSTS 10
#define NUM_LINKS 20

typedef struct Node {
    char name[25];
    struct Node* next;
    struct Node* prev;
} Node;

void create_topology(Node* head) {
    head = malloc(sizeof(Node));
    head->name[0] = '\0';
    head->next = NULL;
    head->prev = NULL;

    for (int i = 1; i < NUM_HOSTS; i++) {
        Node* newNode = malloc(sizeof(Node));
        newNode->name[0] = 'a' + i;
        newNode->next = NULL;
        newNode->prev = head;
        head->next = newNode;
        head = newNode;
    }

    for (int i = 0; i < NUM_LINKS; i++) {
        Node* node1 = malloc(sizeof(Node));
        node1->name[0] = 'a' + rand() % NUM_HOSTS;
        Node* node2 = malloc(sizeof(Node));
        node2->name[0] = 'a' + rand() % NUM_HOSTS;
        link_nodes(node1, node2);
    }
}

void link_nodes(Node* node1, Node* node2) {
    node1->next = node2;
    node2->prev = node1;
}

int main() {
    Node* head = NULL;
    create_topology(head);

    for (Node* node = head->next; node; node = node->next) {
        printf("%s ", node->name);
    }

    printf("\n");

    for (Node* node = head->next; node; node = node->next) {
        printf("%s -> %s\n", node->name, node->prev->name);
    }

    return 0;
}