//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_MESSAGE_LENGTH 512

struct client {
    int sock;
    char name[50];
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT)
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("listen() failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for clients...\n");

    struct client *clients = malloc(MAX_CLIENTS * sizeof(struct client));
    int client_count = 0;

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);

        if (client_sock < 0) {
            perror("accept() failed");
            continue;
        }

        char *message = malloc(MAX_MESSAGE_LENGTH);
        recv(client_sock, message, MAX_MESSAGE_LENGTH, 0);

        // Process message here
        printf("Received message from client: %s\n", message);

        // Send response back to client
        char *response = "Hello, client!";
        send(client_sock, response, strlen(response), 0);

        // Add client to list
        clients[client_count].sock = client_sock;
        strcpy(clients[client_count].name, "Client");
        client_count++;

        if (client_count >= MAX_CLIENTS) {
            break;
        }
    }

    return 0;
}