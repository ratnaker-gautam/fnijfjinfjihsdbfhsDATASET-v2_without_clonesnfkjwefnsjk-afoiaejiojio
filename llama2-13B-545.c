//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct node {
    int sock;
    char name[50];
    struct node* next;
};

struct node* head = NULL;

void recursive_server(int sock) {
    char buffer[50];
    struct node* new_node;

    // Print welcome message
    printf("Welcome to the recursive chat server! Please enter your name: ");

    // Read name from client
    read(sock, buffer, 50);
    new_node = (struct node*) malloc(sizeof(struct node));
    new_node->sock = sock;
    strcpy(new_node->name, buffer);
    new_node->next = head;
    head = new_node;

    // Print list of connected clients
    printf("Connected clients: %s\n", head->name);

    // Recursively call server for each connected client
    for (struct node* current = head; current != NULL; current = current->next) {
        if (current->sock == sock) {
            continue;
        }
        recursive_server(current->sock);
    }
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    bind(sock, (struct sockaddr*) &server_addr, sizeof(server_addr));
    listen(sock, 3);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr*) &client_addr, &client_len);
        recursive_server(client_sock);
    }

    return 0;
}