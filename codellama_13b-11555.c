//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT_RANGE 1000

int main() {
    int sock, n, i, port, sockaddr_len;
    struct sockaddr_in server;
    char *ip_address = "127.0.0.1";
    char *message = "Hello, World!";

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Error creating socket\n");
        return -1;
    }

    // Set the socket address structure
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(ip_address);
    server.sin_port = htons(PORT_RANGE);
    sockaddr_len = sizeof(server);

    // Loop through all ports
    for (i = 0; i < PORT_RANGE; i++) {
        // Try to connect to the server
        if (connect(sock, (struct sockaddr *) &server, sockaddr_len) == 0) {
            printf("Port %d is open\n", ntohs(server.sin_port));

            // Send a message to the server
            n = send(sock, message, strlen(message), 0);
            if (n < 0) {
                printf("Error sending message\n");
                return -1;
            }

            // Receive a message from the server
            n = recv(sock, message, 1024, 0);
            if (n < 0) {
                printf("Error receiving message\n");
                return -1;
            }
            printf("Received message: %s\n", message);

            // Close the socket
            close(sock);
        }
    }

    return 0;
}