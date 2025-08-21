//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock, port;
    struct sockaddr_in server_addr;
    char buff[1024];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    port = get_random_port();
    server_addr.sin_port = htons(port);

    // Bind the socket
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", port);

    // Accept an incoming connection
    sock = accept(sock, NULL, NULL);
    if (sock < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted from %s:%d\n",
           inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

    // Read data from the client
    recv(sock, buff, 1024, 0);
    printf("Client message: %s\n", buff);

    // Send a response back to the client
    char *message = "Hello, client! This is the server.";
    send(sock, message, strlen(message), 0);

    // Close the socket
    close(sock);

    return 0;
}

// Get a random port between 1024 and 65535
int get_random_port() {
    int low = 1024;
    int high = 65535;
    int random_port = low + (rand() % (high - low));
    return random_port;
}