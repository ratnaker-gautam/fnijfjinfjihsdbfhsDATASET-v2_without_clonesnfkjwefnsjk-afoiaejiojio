//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock, port;
    struct sockaddr_in server;
    char buffer[1024];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(0);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, PORT_RANGE) < 0) {
        perror("listening failed");
        exit(1);
    }

    while (1) {
        // Accept an incoming connection
        if ((port = accept(sock, NULL, NULL)) < 0) {
            perror("accept failed");
            exit(1);
        }

        // Send a hello message to the client
        send(port, "Hello, client!", 13, 0);

        // Receive a message from the client
        recv(port, buffer, 1024, 0);

        // Print the received message
        printf("%s\n", buffer);

        // Close the connection
        close(port);
    }

    return 0;
}