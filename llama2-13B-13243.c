//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock, port, i;
    struct sockaddr_in server_addr;
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    port = 0;
    while (1) {
        if ((port = accept(sock, NULL, NULL)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Print the accepted connection information
        printf("Connection accepted from %s on port %d\n",
               inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

        // Scan the specified range of ports
        for (i = 1; i <= PORT_RANGE; i++) {
            // Send a SYN packet to the target port
            if (sendto(sock, "X", 1, 0, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
                perror("Sending failed");
                exit(EXIT_FAILURE);
            }

            // Receive the response packet
            recvfrom(sock, buffer, 256, 0, NULL, NULL);

            // Check if the port is open
            if (buffer[0] == 'O') {
                printf("Port %d is open\n", ntohs(server_addr.sin_port));
            } else {
                printf("Port %d is closed\n", ntohs(server_addr.sin_port));
            }
        }
    }

    // Close the socket
    close(sock);

    return 0;
}