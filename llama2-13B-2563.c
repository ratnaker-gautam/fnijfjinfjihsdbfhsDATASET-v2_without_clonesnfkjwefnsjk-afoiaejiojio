//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sock, port;
    struct sockaddr_in server_addr;
    char buffer[1024];

    if (argc < 2) {
        printf("Usage: %s <ip_address>\n", argv[0]);
        return 1;
    }

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 2;
    }

    // Set the IP address and port number
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    // Set the port range
    port = 1;
    while (port <= PORT_RANGE) {
        // Connect to the server
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connect failed");
            continue;
        }

        // Send a SYN packet to the server
        send(sock, "SYN", 3, 0);

        // Receive the response packet from the server
        recv(sock, buffer, 1024, 0);

        // Check if the response is a SYN-ACK packet
        if (buffer[0] == 'S' && buffer[1] == 'Y' && buffer[2] == 'N' && buffer[3] == 'A' && buffer[4] == 'C' && buffer[5] == 'K') {
            // Print the open port number
            printf("%d is open\n", ntohs(server_addr.sin_port));
        }

        // Close the connection
        close(sock);

        // Increment the port number
        port++;
    }

    // Close the socket
    close(sock);

    return 0;
}