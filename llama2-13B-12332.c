//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/nameser.h>

#define BUFFER_SIZE 1024

struct node {
    int sock;
    char *ip;
    char *port;
    struct node *next;
};

struct list {
    struct node *head;
    struct node *tail;
};

void add_node(struct list *list, char *ip, char *port) {
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->ip = ip;
    new_node->port = port;
    new_node->next = NULL;

    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
}

void remove_node(struct list *list, char *ip, char *port) {
    struct node *node = list->head;
    struct node *prev = NULL;

    while (node != NULL) {
        if (strcmp(node->ip, ip) == 0 && strcmp(node->port, port) == 0) {
            if (prev == NULL) {
                list->head = node->next;
            } else {
                prev->next = node->next;
            }

            free(node);
            return;
        }

        prev = node;
        node = node->next;
    }
}

int main() {
    struct list *list = (struct list *)malloc(sizeof(struct list));
    struct node *node = NULL;

    // Add nodes to the list
    add_node(list, "127.0.0.1", "8080");
    add_node(list, "127.0.0.2", "8081");
    add_node(list, "127.0.0.3", "8082");

    // Remove nodes from the list
    remove_node(list, "127.0.0.2", "8081");
    remove_node(list, "127.0.0.3", "8082");

    // Print the remaining nodes
    struct node *current = list->head;
    while (current != NULL) {
        printf("%s:%d\n", current->ip, current->port);
        current = current->next;
    }

    free(list);
    return 0;
}