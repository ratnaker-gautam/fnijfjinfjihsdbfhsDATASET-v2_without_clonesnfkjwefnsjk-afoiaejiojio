//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 1024

struct client {
    int sock;
    char name[MAX_CLIENT_LENGTH];
};

struct server {
    int sock;
    char message[MAX_SERVER_LENGTH];
};

int main(void) {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct server server;
    server.sock = server_sock;
    server.message[0] = '\0';

    int client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct client client;
    client.sock = client_sock;
    client.name[0] = '\0';

    char buffer[1024];

    // Server loop
    while (1) {
        recvfrom(server.sock, buffer, 1024, 0, NULL, NULL);
        printf("Server received message: %s\n", buffer);

        // Client loop
        while (1) {
            recvfrom(client.sock, buffer, 1024, 0, NULL, NULL);
            printf("Client sent message: %s\n", buffer);

            // Send message from client to server
            sendto(client.sock, "Hello, server!", 13, 0, NULL, NULL);

            // Close client socket
            close(client.sock);

            // Get next client
            client_sock = socket(AF_INET, SOCK_STREAM, 0);
            if (client_sock < 0) {
                perror("socket failed");
                exit(EXIT_FAILURE);
            }

            client.sock = client_sock;
            client.name[0] = '\0';
        }
    }

    // Close server socket
    close(server.sock);

    return 0;
}