//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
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

    printf("Port scanner listening...\n");

    while (1) {
        // Accept an incoming connection
        if ((port = accept(sock, NULL, NULL)) < 0) {
            perror("accept failed");
            continue;
        }

        // Print the discovered port
        printf("Port %d discovered\n", ntohs(server.sin_port));

        // Send a greeting message
        send(port, "Hello, my dear port!", 13, 0);

        // Receive a response (if any)
        recv(port, buffer, 1024, 0);

        // Print the response (if any)
        if (buffer[0]) {
            printf("Received message: %s\n", buffer);
        }

        // Close the socket
        close(port);
    }

    return 0;
}