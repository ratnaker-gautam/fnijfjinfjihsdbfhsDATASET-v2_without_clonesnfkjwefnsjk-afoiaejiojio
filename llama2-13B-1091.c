//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: authentic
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
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(0);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, PORT_RANGE) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening on port %d...\n", server.sin_port);

    while (1) {
        // Accept an incoming connection
        sock = accept(sock, (struct sockaddr *)NULL, NULL);
        if (sock < 0) {
            perror("accept failed");
            exit(1);
        }

        // Get the client's address and port
        getpeername(sock, (struct sockaddr *)&server, sizeof(server));
        printf("Connection from %s:%d\n", inet_ntoa(server.sin_addr), ntohs(server.sin_port));

        // Read data from the client
        read(sock, buffer, 256);
        printf("Client message: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, client!";
        send(sock, message, strlen(message), 0);

        // Close the socket
        close(sock);
    }

    return 0;
}