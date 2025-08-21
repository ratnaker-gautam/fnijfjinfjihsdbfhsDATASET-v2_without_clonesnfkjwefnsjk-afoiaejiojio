//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_MESSAGE_LENGTH 1024

struct client {
    int sock;
    char name[50];
};

int main(void) {
    int listen_sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[1024];

    // Create the listening socket
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(1234);

    // Bind the listening socket to the address and port
    if (bind(listen_sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    client_sock = accept(listen_sock, (struct sockaddr *)&client, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Print the client address and port
    printf("Client connected from %s port %d\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Loop forever to handle incoming messages
    while (1) {
        // Read a message from the client
        read(client_sock, buffer, MAX_MESSAGE_LENGTH);

        // Print the message
        printf("Received message from client: %s\n", buffer);

        // Send a response back to the client
        char* message = "Hello, client!";
        send(client_sock, message, strlen(message), 0);

        // Wait for the client to send more messages
        sleep(1);
    }

    // Close the client socket
    close(client_sock);

    // Close the listening socket
    close(listen_sock);

    return 0;
}