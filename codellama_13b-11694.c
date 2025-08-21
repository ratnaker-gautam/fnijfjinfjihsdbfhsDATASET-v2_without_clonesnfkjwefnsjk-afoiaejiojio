//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: Claude Shannon
/*
*  Port Scanner
*
*  Created by: [Your Name]
*  Date: [Current Date]
* 
*  This program is a port scanner that scans a given IP address for open ports.
*  It uses the `socket` and `inet_pton` functions to create a socket and convert the IP address to a binary representation.
*  It then uses a `for` loop to iterate over a range of ports and check if each port is open using the `connect` function.
*  If a port is open, the program will print the port number and the IP address.
*
*  Usage:
*  ./port_scanner <IP address>
*
*  Example:
*  ./port_scanner 192.168.0.1
*
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server;
    struct sockaddr_in client;
    socklen_t client_len;
    char buffer[1024];
    char *ip_addr;
    int port;

    // Check if the IP address was passed as an argument
    if (argc < 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    // Get the IP address from the argument
    ip_addr = argv[1];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT_RANGE);
    inet_pton(AF_INET, ip_addr, &server.sin_addr);

    // Set up the client address
    memset(&client, 0, sizeof(client));
    client.sin_family = AF_INET;
    client.sin_port = htons(PORT_RANGE);
    inet_pton(AF_INET, ip_addr, &client.sin_addr);

    // Loop over the range of ports
    for (port = 0; port < PORT_RANGE; port++) {
        // Connect to the port
        if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
            // If the connection failed, it's not open
            continue;
        }

        // If the connection succeeded, it's open
        printf("Port %d is open on %s\n", port, ip_addr);

        // Close the connection
        close(sockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}