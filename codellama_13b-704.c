//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: excited
// A unique C Port Scanner example program in an excited style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE_START 1024
#define PORT_RANGE_END 65535

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <ip address>\n", argv[0]);
        return 1;
    }

    char *ip_address = argv[1];
    char port_range[8];
    int port_range_length = snprintf(port_range, sizeof(port_range), "%d-%d", PORT_RANGE_START, PORT_RANGE_END);

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Set up the socket address structure
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = 0;
    server_address.sin_addr.s_addr = inet_addr(ip_address);

    // Scan the port range
    for (int port = PORT_RANGE_START; port <= PORT_RANGE_END; port++) {
        // Set the port number
        server_address.sin_port = htons(port);

        // Try to connect to the server
        if (connect(sock, (struct sockaddr *)&server_address, sizeof(server_address)) == 0) {
            // Connection successful, print the open port
            printf("Open port: %d\n", port);
        }
    }

    // Close the socket
    close(sock);

    return 0;
}