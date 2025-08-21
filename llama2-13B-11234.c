//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];
    int bytes_sent, bytes_received;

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

    printf("Server listening on port %d...\n", PORT);

    // Accept an incoming connection
    client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted from client IP address %s and port %d...\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Send a message to the client
    strcpy(buffer, "Hello, client!");
    bytes_sent = send(client_sock, buffer, strlen(buffer), 0);
    if (bytes_sent < 0) {
        perror("Sending failed");
        exit(EXIT_FAILURE);
    }
    printf("Message sent to client: %s\n", buffer);

    // Receive a message from the client
    bytes_received = recv(client_sock, buffer, 256, 0);
    if (bytes_received < 0) {
        perror("Receiving failed");
        exit(EXIT_FAILURE);
    }
    printf("Message received from client: %s\n", buffer);

    // Close the sockets
    close(sock);
    close(client_sock);

    return 0;
}