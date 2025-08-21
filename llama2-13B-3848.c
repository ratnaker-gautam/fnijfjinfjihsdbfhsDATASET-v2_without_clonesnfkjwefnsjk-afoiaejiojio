//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define MAX_MESSAGE_LENGTH 1024

struct client_info {
    int sock;
    char name[50];
};

int main() {
    int listen_sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[MAX_MESSAGE_LENGTH];
    int num_clients = 0;

    // Create the listening socket
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(1234);

    // Bind the listening socket to the address and port
    if (bind(listen_sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        // Accept an incoming connection
        client_sock = accept(listen_sock, (struct sockaddr *)&client, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Get the client's name
        recvfrom(client_sock, buffer, MAX_MESSAGE_LENGTH, 0, (struct sockaddr *)&client, &client_len);
        printf("New client connection from %s\n", buffer);

        // Handle the client's messages
        while (1) {
            recvfrom(client_sock, buffer, MAX_MESSAGE_LENGTH, 0, (struct sockaddr *)&client, &client_len);
            if (strcmp(buffer, "QUIT") == 0) {
                break;
            }
            printf("Received message from %s: %s\n", client.sin_addr.s_addr, buffer);
            sendto(client_sock, "Hello, dear client!", 13, 0, (struct sockaddr *)&client, client_len);
        }

        // Close the client connection
        close(client_sock);
        num_clients--;
    }

    return 0;
}