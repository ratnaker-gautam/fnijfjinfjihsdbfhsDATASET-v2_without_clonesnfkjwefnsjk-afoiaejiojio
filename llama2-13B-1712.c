//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct message {
    char *data;
    int length;
};

int main() {
    int sock, client_sock;
    struct sockaddr_in server, client;
    struct message message;
    socklen_t client_len = sizeof(client);

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    // Accept an incoming connection
    client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted from client IP address: %s\n",
           inet_ntoa(client.sin_addr));

    // Read data from the client
    read(client_sock, &message, sizeof(message));
    printf("Received message from client: %s\n", message.data);

    // Send a response back to the client
    char *response = "Hello, client!";
    send(client_sock, response, strlen(response), 0);

    // Close the socket
    close(client_sock);

    return 0;
}