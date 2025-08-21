//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <utime.h>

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
    char message[256];
    struct client clients[MAX_CLIENTS];
    int num_clients = 0;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(1234);

    // Bind the server socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", server.sin_port);

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            exit(1);
        }

        // Add the client to the list of connected clients
        clients[num_clients].sock = client_sock;
        strcpy(clients[num_clients].name, "Unknown");
        num_clients++;

        // Handle incoming messages from clients
        while (1) {
            read(client_sock, message, 256);
            printf("Received message from client: %s\n", message);

            // Send the message to all other clients
            for (int i = 0; i < num_clients; i++) {
                if (clients[i].sock != client_sock) {
                    send(clients[i].sock, message, strlen(message), 0);
                }
            }
        }
    }

    // Close the server socket
    close(sock);

    return 0;
}