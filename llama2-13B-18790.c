//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 1024

// Structure to hold client and server information
typedef struct {
    char client_name[MAX_CLIENT_LENGTH];
    char server_name[MAX_SERVER_LENGTH];
    int client_fd;
    int server_fd;
} client_server_info_t;

// Function to create a new client and server socket
int create_sockets(int* client_fd, int* server_fd) {
    int sock_client, sock_server;

    // Create a new client socket
    sock_client = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_client < 0) {
        perror("Error creating client socket");
        return -1;
    }

    // Set address and port for the client socket
    struct sockaddr_in client_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = INADDR_ANY
    };
    if (bind(sock_client, (struct sockaddr*) &client_addr, sizeof(client_addr)) < 0) {
        perror("Error binding client socket");
        close(sock_client);
        return -1;
    }

    // Listen for incoming connections on the client socket
    if (listen(sock_client, 3) < 0) {
        perror("Error listening on client socket");
        close(sock_client);
        return -1;
    }

    // Create a new server socket
    sock_server = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_server < 0) {
        perror("Error creating server socket");
        return -1;
    }

    // Set address and port for the server socket
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(4567),
        .sin_addr.s_addr = INADDR_ANY
    };
    if (bind(sock_server, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding server socket");
        close(sock_server);
        return -1;
    }

    // Listen for incoming connections on the server socket
    if (listen(sock_server, 3) < 0) {
        perror("Error listening on server socket");
        close(sock_server);
        return -1;
    }

    // Save the file descriptors for the client and server sockets
    *client_fd = sock_client;
    *server_fd = sock_server;

    return 0;
}

// Function to handle incoming connections on the client and server sockets
void handle_connections(int client_fd, int server_fd) {
    // Loop indefinitely to handle incoming connections
    while (1) {
        // Accept an incoming connection on the server socket
        int incoming_fd = accept(server_fd, NULL, NULL);
        if (incoming_fd < 0) {
            perror("Error accepting incoming connection");
            continue;
        }

        // Create a new client and server structure to hold information about the connection
        client_server_info_t client_server_info;
        memset(&client_server_info, 0, sizeof(client_server_info_t));

        // Get the client name and address
        char client_name[MAX_CLIENT_LENGTH];
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        getpeername(incoming_fd, (struct sockaddr*) &client_addr, &client_addr_len);
        strcpy(client_server_info.client_name, client_name);

        // Set up the client and server socket addresses
        client_server_info.client_fd = incoming_fd;
        client_server_info.server_fd = server_fd;

        // Recursively call the handle_connections function for the client and server sockets
        handle_connections(client_server_info.client_fd, client_server_info.server_fd);
    }
}

int main() {
    int client_fd, server_fd;

    // Create the client and server sockets
    if (create_sockets(&client_fd, &server_fd) < 0) {
        perror("Error creating sockets");
        return -1;
    }

    // Handle incoming connections on the client and server sockets
    handle_connections(client_fd, server_fd);

    return 0;
}