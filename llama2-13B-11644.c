//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: standalone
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
    char hostname[100];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set the address and port of the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(0);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    // Loop to listen for incoming connections
    while (1) {
        // Accept an incoming connection
        if ((port = accept(sock, NULL, NULL)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Get the IP address and port number of the client
        getnameinfo((struct sockaddr *)&server_addr, sizeof(server_addr), hostname, 100, NULL, 0, NULL);
        printf("Connection from %s on port %d\n", hostname, ntohs(server_addr.sin_port));

        // Send a message to the client
        send(port, "Hello, client!", 13, 0);

        // Close the connection
        close(port);
    }

    // Close the socket
    close(sock);

    return 0;
}