//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sock = 0;
    struct sockaddr_in server_addr;
    socklen_t client_len = sizeof(server_addr);
    char buffer[1024];
    int port = 0;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(0);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, PORT_RANGE) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening on port %d...\n", server_addr.sin_port);

    while (1) {
        // Accept an incoming connection
        sock = accept(sock, (struct sockaddr *)&server_addr, &client_len);
        if (sock < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read data from the client
        read(sock, buffer, 1024);
        printf("Received message from client: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, client!";
        send(sock, message, strlen(message), 0);

        // Close the socket
        close(sock);
    }

    return 0;
}