//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: distributed
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    char buffer[BUFFER_SIZE];
    char *message = "Hello, client!";
    int length = strlen(message);

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", server.sin_port);

    // Accept an incoming connection
    client_sock = accept(sock, (struct sockaddr *)&client, (socklen_t*)&client.sin_addr);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(1);
    }

    // Send the message to the client
    send(client_sock, message, length, 0);

    // Receive the message from the client
    recv(client_sock, buffer, BUFFER_SIZE, 0);

    // Print the received message
    printf("Received message from client: %s\n", buffer);

    // Close the socket
    close(client_sock);

    return 0;
}