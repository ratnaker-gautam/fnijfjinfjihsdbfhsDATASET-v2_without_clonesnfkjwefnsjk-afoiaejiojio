//LLAMA2-13B DATASET v1.0 Category: Linked list operations ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct Node {
    int data;
    struct Node *next;
};

struct List {
    struct Node *head;
};

void createList(struct List *list) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->data = 1;
    node->next = NULL;
    list->head = node;
}

void addToList(struct List *list, int data) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->data = data;
    node->next = list->head;
    list->head = node;
}

int getFromList(struct List *list) {
    int data = list->head->data;
    list->head = list->head->next;
    free(list->head);
    return data;
}

void printList(struct List *list) {
    struct Node *current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    struct List list;
    createList(&list);

    // Distributed list operations
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Add nodes to the list
    addToList(&list, 2);
    addToList(&list, 4);
    addToList(&list, 6);

    // Get nodes from the list
    int data1 = getFromList(&list);
    int data2 = getFromList(&list);
    int data3 = getFromList(&list);

    // Print the list
    printList(&list);

    // Remove nodes from the list
    removeNode(&list, 2);
    removeNode(&list, 4);

    // Print the updated list
    printList(&list);

    close(sock);
    return 0;
}

void removeNode(struct List *list, int data) {
    struct Node *current = list->head;
    struct Node *prev = NULL;

    while (current != NULL) {
        if (current->data == data) {
            if (prev == NULL) {
                list->head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}