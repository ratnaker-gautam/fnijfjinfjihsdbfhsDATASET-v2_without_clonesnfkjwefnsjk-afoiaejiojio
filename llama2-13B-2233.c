//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct node {
    int id;
    struct node *next;
};

struct list {
    struct node *head;
};

int main() {
    int sock, client_sock;
    struct sockaddr_in server, client;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(sock, NULL, NULL)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Create a new node for the client
        struct node *new_node = (struct node *)malloc(sizeof(struct node));
        new_node->id = client_sock;
        new_node->next = NULL;

        // Add the new node to the list of clients
        struct list *head = (struct list *)malloc(sizeof(struct list));
        head->head = new_node;

        // Print the list of clients
        print_list(head);

        // Send a message to the client
        send(client_sock, "Hello, client!", 13, 0);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}

void print_list(struct list *head) {
    struct node *current = head->head;
    while (current != NULL) {
        printf("%d ", current->id);
        current = current->next;
    }
    printf("\n");
}