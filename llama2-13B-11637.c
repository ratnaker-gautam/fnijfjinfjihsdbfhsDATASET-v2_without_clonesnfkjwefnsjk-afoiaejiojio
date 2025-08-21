//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define MAX_MESSAGE_LENGTH 1024

struct client {
    int sock;
    char name[50];
};

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT)
    };

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(server_sock, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(1);
    }

    while (1) {
        struct client client;
        int client_sock = accept(server_sock, (struct sockaddr *)NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        printf("New client connected from IP address %s\n", inet_ntoa(server_addr.sin_addr));

        // Read client name
        printf("Please enter your name: ");
        fgets(client.name, 50, stdin);
        client.name[strcspn(client.name, "\n")] = 0;

        // Broadcast message to all clients
        printf("Client %s connected\n", client.name);
        sendto(client_sock, "Client %s connected\n", client.name, 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

        // Handle client messages
        while (1) {
            char message[MAX_MESSAGE_LENGTH];
            printf("Client %s: ", client.name);
            fgets(message, MAX_MESSAGE_LENGTH, stdin);
            message[strcspn(message, "\n")] = 0;
            sendto(client_sock, message, strlen(message), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
        }

        close(client_sock);
    }

    close(server_sock);
    return 0;
}