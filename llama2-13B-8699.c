//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_CLIENTS 5

struct client {
    int sock;
    char name[50];
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, MAX_CLIENTS);

    char buffer[MAX_MESSAGE_LENGTH];
    int client_sock;

    while (1) {
        client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        printf("New client connected: %s\n", inet_ntoa(server_addr.sin_addr));

        // Handle client messages here
        recvfrom(client_sock, buffer, MAX_MESSAGE_LENGTH, 0, NULL, NULL);
        printf("Received message from client: %s\n", buffer);

        // Send a romantic message back to the client
        char *message = "My dearest, my heart beats for thee. Will thou be mine? 💕";
        sendto(client_sock, message, strlen(message), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

        close(client_sock);
    }

    return 0;
}