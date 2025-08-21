//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void)
{
    int sock, port;
    struct sockaddr_in server_addr;
    char buffer[256];

    // Initialize the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    // Set up the port range to scan
    port = 1;
    while (port <= PORT_RANGE) {
        // Send a SYN packet to the server to initiate the scan
        if (send(sock, "SYN", 3, 0) < 0) {
            perror("Send failed");
            exit(EXIT_FAILURE);
        }

        // Receive the response from the server
        recv(sock, buffer, 256, 0);

        // Check if the port is open
        if (buffer[0] == 'O') {
            printf("Port %d is open\n", port);
        } else {
            printf("Port %d is closed\n", port);
        }

        // Increment the port number
        port++;
    }

    // Close the socket
    close(sock);

    return 0;
}