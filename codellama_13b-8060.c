//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: minimalist
/*
 * Port Scanner Example
 *
 * Author: [Your Name]
 * Date:   [Current Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_MIN 1
#define PORT_MAX 65535

int main(int argc, char *argv[]) {
    // Check command-line arguments
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ip_address>\n", argv[0]);
        return 1;
    }

    // Get the IP address from the command-line argument
    char *ip_address = argv[1];

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    // Set the port range
    int port_range[2] = { PORT_MIN, PORT_MAX };

    // Loop through the port range
    for (int i = port_range[0]; i <= port_range[1]; i++) {
        // Set the port
        struct sockaddr_in address;
        address.sin_family = AF_INET;
        address.sin_port = htons(i);
        inet_pton(AF_INET, ip_address, &address.sin_addr);

        // Connect to the port
        if (connect(sock, (struct sockaddr *)&address, sizeof(address)) == 0) {
            printf("Port %d is open\n", i);
            close(sock);
        }
    }

    // Close the socket
    close(sock);

    return 0;
}