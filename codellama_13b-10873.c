//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: complex
/*
 * C Port Scanner Example Program
 *
 * Author: [Your Name]
 * Date: [Current Date]
 *
 * Description: This program is a simple port scanner that scans a given IP address
 * and prints the open ports.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE_MIN 1
#define PORT_RANGE_MAX 1024
#define IP_ADDRESS "127.0.0.1"

int main(int argc, char *argv[]) {
    // Check if the IP address is valid
    if (argc != 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    // Convert the IP address to a sockaddr_in structure
    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(argv[1]);

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Failed to create socket\n");
        return 1;
    }

    // Loop through the port range and check if the port is open
    for (int port = PORT_RANGE_MIN; port <= PORT_RANGE_MAX; port++) {
        // Connect to the server
        server.sin_port = htons(port);
        if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
            // Print the open port
            printf("Port %d is open\n", port);

            // Close the socket
            close(sock);
        }
    }

    // Close the socket
    close(sock);

    return 0;
}