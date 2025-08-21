//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: complete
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

    // Set the address of the server to scan
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // default port for HTTP
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr); // loopback address

    // Set the range of ports to scan
    port = 1024;
    while (port <= 65535) {
        // Create a socket option to bind the socket to the specific port
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("Socket creation failed");
            exit(1);
        }

        // Set the address of the server to bind
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr); // loopback address

        // Bind the socket to the specific port
        if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("Binding failed");
            exit(1);
        }

        // Listen for incoming connections
        if (listen(sock, 3) < 0) {
            perror("Listening failed");
            exit(1);
        }

        // Accept an incoming connection
        sock = accept(sock, (struct sockaddr *)NULL, NULL);
        if (sock < 0) {
            perror("Accepting failed");
            exit(1);
        }

        // Print the IP address and port number of the connected client
        printf("Connected from IP address: %s and port %d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

        // Close the socket
        close(sock);

        // Increment the port number for the next iteration
        port++;
    }

    // Close the socket
    close(sock);

    return 0;
}