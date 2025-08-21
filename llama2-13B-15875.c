//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to represent the client and server sockets
struct socket_t {
    int sock;
    struct socket_t *next;
};

// Function to create a new client or server socket
int socket_create(int domain, int type, int protocol) {
    int sock = socket(domain, type, protocol);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to listen for incoming connections on a server
void server_listen(int sock) {
    listen(sock, 3); // listen for 3 incoming connections
}

// Function to accept an incoming connection on a server
struct socket_t *server_accept(int sock) {
    struct socket_t *client = accept(sock, NULL, NULL);
    if (client == NULL) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    return client;
}

// Function to send and receive data between client and server
void client_send_recursive(struct socket_t *client, char *message) {
    send(client->sock, message, strlen(message), 0);
    struct socket_t *next_client = client->next;
    if (next_client != NULL) {
        client_send_recursive(next_client, message);
    }
}

// Function to handle incoming connections on a server
void server_handle_connection(struct socket_t *server, char *message) {
    struct socket_t *client = server_accept(server->sock);
    if (client != NULL) {
        char *received_message = malloc(100);
        recv(client->sock, received_message, 100, 0);
        printf("Received message from client: %s\n", received_message);
        client_send_recursive(client, "Hello, client!");
        free(received_message);
    }
}

int main() {
    // Create a server socket
    int server_sock = socket_create(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server_sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address and listen for incoming connections
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };
    server_listen(server_sock);

    // Create a client socket
    int client_sock = socket_create(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (client_sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Connect the client to the server
    struct sockaddr_in client_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_LOOPBACK
    };
    connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr));

    // Start the client and server loops
    struct socket_t *client_queue = NULL;
    struct socket_t *server_queue = NULL;
    while (1) {
        if (client_queue != NULL) {
            // Send message from client to server
            char message[] = "Hello, server!";
            client_send_recursive(client_queue, message);
            // Receive message from server
            struct socket_t *next_server = server_queue;
            if (next_server != NULL) {
                server_handle_connection(next_server, message);
            }
        }

        // Check if there are any incoming connections on the server
        if (server_queue != NULL) {
            // Accept the incoming connection
            struct socket_t *new_client = server_accept(server_sock);
            if (new_client != NULL) {
                // Add the new client to the end of the client queue
                new_client->next = client_queue;
                client_queue = new_client;
            }
        }

        // Check if there are any clients in the queue
        if (client_queue != NULL) {
            // Send the next client's message to the server
            struct socket_t *next_client = client_queue;
            char message[] = "Hello, server!";
            client_send_recursive(next_client, message);
        }
    }

    return 0;
}