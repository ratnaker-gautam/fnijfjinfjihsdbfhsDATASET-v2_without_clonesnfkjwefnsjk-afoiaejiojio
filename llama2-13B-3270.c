//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_NAME_LEN 20
#define MAX_MESSAGE_LEN 100

// Structure to store client information
typedef struct {
    char name[MAX_CLIENT_NAME_LEN];
    char message[MAX_MESSAGE_LEN];
} client_info_t;

// Function to create a new client socket
int create_client_socket(int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating client socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(port),
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        exit(EXIT_FAILURE);
    }

    return sock;
}

// Function to send and receive messages between client and server
void handle_messages(int sock) {
    char buffer[MAX_MESSAGE_LEN];
    int bytes_received = recv(sock, buffer, MAX_MESSAGE_LEN, 0);
    if (bytes_received < 0) {
        perror("Error receiving message");
        exit(EXIT_FAILURE);
    }

    printf("Received message from client: %s\n", buffer);

    char message[MAX_MESSAGE_LEN];
    fgets(message, MAX_MESSAGE_LEN, stdin);
    send(sock, message, strlen(message), 0);
}

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Error creating server socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
    };

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding server socket");
        exit(EXIT_FAILURE);
    }

    if (listen(server_sock, 3) < 0) {
        perror("Error listening for connections");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", server_addr.sin_port);

    while (1) {
        int client_sock = accept(server_sock, NULL, NULL);
        if (client_sock < 0) {
            perror("Error accepting client connection");
            exit(EXIT_FAILURE);
        }

        client_info_t client_info;
        read(client_sock, &client_info, sizeof(client_info_t));

        printf("New client connected: %s\n", client_info.name);

        handle_messages(client_sock);

        close(client_sock);
    }

    close(server_sock);
    return 0;
}