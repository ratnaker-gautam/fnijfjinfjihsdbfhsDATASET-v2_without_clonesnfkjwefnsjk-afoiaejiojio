//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <net/if.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_BUFFER_SIZE 1024

struct client_info {
    int sock;
    char *name;
    char *ip;
};

int main(int argc, char *argv[]) {
    int listen_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_BUFFER_SIZE];
    struct client_info clients[MAX_CLIENTS];

    // Create the listener socket
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Bind the listener socket to the address and port
    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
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
        client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Print the client's IP address and port
        printf("Connection accepted from client IP: %s, port: %d\n",
            inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Create a new client structure to store the client's information
        struct client_info *client = &clients[0];
        client->sock = client_sock;
        client->name = strdup("Unknown");
        client->ip = inet_ntoa(client_addr.sin_addr);

        // Read data from the client
        read(client_sock, buffer, MAX_BUFFER_SIZE);
        printf("Client message: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, client!";
        send(client_sock, message, strlen(message), 0);

        // Close the client socket when finished
        close(client_sock);
    }

    return 0;
}