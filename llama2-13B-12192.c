//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PLAYERS 10
#define MAX_MESSAGE_LENGTH 1024

// Structure to hold player information
struct player {
    char name[50];
    char message[MAX_MESSAGE_LENGTH];
};

// Function to create a socket
int create_socket(void) {
    int sock;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to connect to a server
int connect_to_server(int sock, struct sockaddr_in server_addr) {
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to send a message to all connected players
void send_message_to_all(int sock, char *message) {
    struct sockaddr_in all_players;
    all_players.sin_family = AF_INET;
    all_players.sin_port = htons(1234);
    inet_pton(AF_INET, "127.0.0.1", &all_players.sin_addr);
    sendto(sock, message, strlen(message), 0, (struct sockaddr *)&all_players, sizeof(all_players));
}

// Function to receive a message from a client
char *receive_message(int sock) {
    char buffer[1024];
    recv(sock, buffer, 1024, 0);
    return buffer;
}

// Function to handle player connections
void handle_connections(int sock) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    printf("New player connected: %s\n", client_addr.sin_addr.s_addr);

    // Handle client messages
    char message[1024];
    recv(client_sock, message, 1024, 0);
    printf("Client message: %s\n", message);

    // Send message to all connected players
    send_message_to_all(sock, message);

    // Close client socket
    close(client_sock);
}

int main(void) {
    int sock = create_socket();
    if (sock < 0) {
        exit(EXIT_FAILURE);
    }

    // Bind socket to port 1234
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1234);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_PLAYERS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Handle incoming connections
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }
        handle_connections(client_sock);
    }

    return 0;
}