//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#define PORT 8080

// Structure to represent a client connection
struct client_conn {
    int sock;  // Socket for client connection
    char *name; // Name of the client
};

// Function to handle incoming client connections
void handle_client_connection(int sock) {
    struct client_conn *new_conn;
    new_conn = malloc(sizeof(struct client_conn));
    new_conn->sock = sock;
    new_conn->name = malloc(100);
    read(sock, new_conn->name, 100);
    printf("New client connection from %s\n", new_conn->name);

    // Asynchronous call to handle client requests
    async_handle_client_req(new_conn);
}

// Function to handle client requests asynchronously
void async_handle_client_req(struct client_conn *conn) {
    printf("Client request received from %s\n", conn->name);

    // Asynchronous call to serve the client request
    go_serve_client_req(conn);
}

// Function to serve the client request
void go_serve_client_req(struct client_conn *conn) {
    printf("Serving client request from %s\n", conn->name);

    // Send a response back to the client
    char *message = "Hello, client!";
    send(conn->sock, message, strlen(message), 0);

    // Close the client connection
    close(conn->sock);
}

int main(int argc, char *argv[]) {
    // Create a server socket
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number for the server
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the server socket to the address and port
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming client connections
    if (listen(server_sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Asynchronous call to handle incoming client connections
    while (1) {
        int client_sock = accept(server_sock, NULL, NULL);
        handle_client_connection(client_sock);
    }

    return 0;
}