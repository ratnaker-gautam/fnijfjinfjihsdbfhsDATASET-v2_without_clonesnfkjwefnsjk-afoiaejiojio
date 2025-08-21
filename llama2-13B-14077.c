//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: curious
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
        perror("Socket creation failed");
        exit(1);
    }

    // Set the port range to scan
    port = 0;
    while (port < PORT_RANGE) {
        // Create a server address structure
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

        // Connect to the server
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("Connection failed");
            continue;
        }

        // Send a request to the server
        send(sock, "Hello, world!", 13, 0);

        // Receive a response from the server
        recv(sock, hostname, 100, 0);

        // Print the response
        printf("Server: %s\n", hostname);

        // Increment the port number
        port++;
    }

    // Close the socket
    close(sock);

    return 0;
}