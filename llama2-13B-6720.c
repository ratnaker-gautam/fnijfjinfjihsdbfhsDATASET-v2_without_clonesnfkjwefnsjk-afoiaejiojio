//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sock, port;
    struct sockaddr_in server;
    char buffer[1024];

    // Initialize the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_port = htons(0);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Set up the port range to scan
    port = 1024;

    // Start the scan
    while (port < 65536) {
        // Create a socket and connect it to the server
        int client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("socket() failed");
            exit(EXIT_FAILURE);
        }

        // Set up the client address
        struct sockaddr_in client;
        client.sin_family = AF_INET;
        client.sin_port = htons(port);
        inet_pton(AF_INET, "127.0.0.1", &client.sin_addr);

        // Connect the client to the server
        if (connect(client_sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
            perror("connect() failed");
            exit(EXIT_FAILURE);
        }

        // Send a SYN packet to the server
        send(client_sock, "SYN", 3, 0);

        // Receive the server's response
        recv(client_sock, buffer, 1024, 0);

        // Check if the server responded with a SYN-ACK packet
        if (buffer[0] == 'S' && buffer[1] == 'Y' && buffer[2] == 'N' && buffer[3] == 'A' && buffer[4] == 'K') {
            // Print the open port
            printf("Port %d is open\n", ntohs(server.sin_port));
        }

        // Close the client socket
        close(client_sock);

        // Increment the port and continue the scan
        port++;
    }

    // Close the server socket
    close(sock);

    return 0;
}