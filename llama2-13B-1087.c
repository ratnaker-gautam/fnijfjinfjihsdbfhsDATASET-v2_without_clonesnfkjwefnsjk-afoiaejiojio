//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

#define MAX_CLIENTS 5
#define MAX_MESSAGE_LENGTH 256

struct client {
    int sock;
    char name[50];
};

int main(void) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char message[MAX_MESSAGE_LENGTH];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("RetroChat Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read the client's name
        printf("New client connected: %s\n", client.sin_addr.s_addr);
        scanf("%49s", message);
        printf("Client %s has joined the chat\n", message);

        // Broadcast the client's name to all other clients
        sendto(sock, message, strlen(message), 0, (struct sockaddr *)&client, client_len);

        // Loop forever, reading and sending messages
        while (1) {
            recvfrom(client_sock, message, MAX_MESSAGE_LENGTH, 0, (struct sockaddr *)&client, &client_len);
            printf("Client %s says: %s\n", client.sin_addr.s_addr, message);
            sendto(sock, message, strlen(message), 0, (struct sockaddr *)&client, client_len);
        }
    }

    return 0;
}