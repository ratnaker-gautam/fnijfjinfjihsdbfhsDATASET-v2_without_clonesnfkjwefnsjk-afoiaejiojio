//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold the client and server information
struct client_server {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[1024];
};

// Function to create the server socket
int create_server_socket() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating server socket");
        exit(EXIT_FAILURE);
    }

    // Set address and port number for the server
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding server socket");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("Error listening on server socket");
        exit(EXIT_FAILURE);
    }

    return sock;
}

// Function to create the client socket
int create_client_socket(struct client_server *client_server) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating client socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (connect(sock, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server socket");
        exit(EXIT_FAILURE);
    }

    client_server->sock = sock;
    client_server->server_addr = server_addr;

    return sock;
}

// Function to send and receive data between client and server
int send_receive(int sock, char *message) {
    int sent = send(sock, message, strlen(message), 0);
    if (sent < 0) {
        perror("Error sending message");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    int received = recv(sock, buffer, 1024, 0);
    if (received < 0) {
        perror("Error receiving message");
        exit(EXIT_FAILURE);
    }

    printf("Received message: %s\n", buffer);

    return received;
}

int main(int argc, char *argv[]) {
    // Create the server socket
    int server_sock = create_server_socket();

    // Create the client socket
    struct client_server client_server;
    client_server.sock = create_client_socket(&client_server);

    // Loop until the client sends the "QUIT" message
    while (1) {
        // Receive the client's message
        char buffer[1024];
        int received = recv(client_server.sock, buffer, 1024, 0);
        if (received < 0) {
            perror("Error receiving message");
            exit(EXIT_FAILURE);
        }

        // Send the server's response
        char *message = "Hello, client!";
        int sent = send(server_sock, message, strlen(message), 0);
        if (sent < 0) {
            perror("Error sending message");
            exit(EXIT_FAILURE);
        }

        // Print the received message
        printf("Received message: %s\n", buffer);

        // Check if the client sent the "QUIT" message
        if (strcmp(buffer, "QUIT") == 0) {
            break;
        }
    }

    // Close the client and server sockets
    close(client_server.sock);
    close(server_sock);

    return 0;
}