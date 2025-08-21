//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: intelligent
// A unique C Port Scanner example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_PORTS 1024

int main(int argc, char *argv[]) {
    // Check the number of arguments
    if (argc != 2) {
        printf("Usage: %s <ip_address>\n", argv[0]);
        return 1;
    }

    // Get the IP address from the command line argument
    char *ip_address = argv[1];

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // Create a socket address structure
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(0);
    addr.sin_addr.s_addr = inet_addr(ip_address);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Get the local address and port number
    socklen_t addrlen = sizeof(addr);
    getsockname(sock, (struct sockaddr *)&addr, &addrlen);
    char *local_ip_address = inet_ntoa(addr.sin_addr);
    unsigned short local_port = ntohs(addr.sin_port);

    // Print the local address and port number
    printf("Local address: %s:%hu\n", local_ip_address, local_port);

    // Scan for open ports
    for (int port = 1; port <= MAX_PORTS; port++) {
        // Create a socket
        int port_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (port_sock < 0) {
            perror("socket");
            return 1;
        }

        // Create a socket address structure
        struct sockaddr_in port_addr;
        memset(&port_addr, 0, sizeof(port_addr));
        port_addr.sin_family = AF_INET;
        port_addr.sin_port = htons(port);
        port_addr.sin_addr.s_addr = inet_addr(ip_address);

        // Connect to the server
        if (connect(port_sock, (struct sockaddr *)&port_addr, sizeof(port_addr)) < 0) {
            perror("connect");
            return 1;
        }

        // Get the local address and port number
        socklen_t port_addrlen = sizeof(port_addr);
        getsockname(port_sock, (struct sockaddr *)&port_addr, &port_addrlen);
        char *port_ip_address = inet_ntoa(port_addr.sin_addr);
        unsigned short port_port = ntohs(port_addr.sin_port);

        // Print the local address and port number
        printf("Port %d: %s:%hu\n", port, port_ip_address, port_port);

        // Close the socket
        close(port_sock);
    }

    // Close the socket
    close(sock);

    return 0;
}