//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: minimalist
/* C Port Scanner */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT_RANGE_START 1024
#define PORT_RANGE_END 65535
#define MAX_PORTS 1000

int main(int argc, char *argv[]) {
    // Check if there are enough arguments
    if (argc < 2) {
        printf("Usage: %s <ip_address>\n", argv[0]);
        return 1;
    }

    // Get the IP address to scan
    char *ip_address = argv[1];

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket()");
        return 1;
    }

    // Set the IP address and port number
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT_RANGE_START);
    addr.sin_addr.s_addr = inet_addr(ip_address);

    // Loop through the port range
    for (int port = PORT_RANGE_START; port <= PORT_RANGE_END; port++) {
        // Set the port number
        addr.sin_port = htons(port);

        // Connect to the port
        if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) == 0) {
            // Port is open
            printf("Port %d is open\n", port);
        }

        // Close the socket
        close(sock);
    }

    return 0;
}