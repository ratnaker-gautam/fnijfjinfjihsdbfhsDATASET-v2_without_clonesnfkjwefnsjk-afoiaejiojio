//LLAMA2-13B DATASET v1.0 Category: Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_MESSAGE_LENGTH 256

struct client {
    int sock;
    char name[50];
};

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(9999),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, MAX_CLIENTS);

    printf("Server listening on port %d...\n", server_addr.sin_port);

    while (1) {
        struct client client;
        int client_sock = accept(sock, (struct sockaddr *)NULL, NULL);

        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("New client connected! Name: %s\n", argv[1]);

        // Handle client messages
        char message[MAX_MESSAGE_LENGTH];
        read(client_sock, message, MAX_MESSAGE_LENGTH);
        printf("Client message: %s\n", message);

        // Send a response back to the client
        char *response = "Hello, client!";
        send(client_sock, response, strlen(response), 0);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}