//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sock, port, i;
    struct sockaddr_in server_addr;
    char buffer[256];

    if (argc < 2) {
        printf("Usage: %s <IP_ADDRESS>\n", argv[0]);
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

    // Scan the specified IP address range for open ports
    for (port = 1; port <= PORT_RANGE; port++) {
        // Create a socket and connect to the specified IP address and port
        connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

        // Send a SYN packet to the server to check if it's open
        send(sock, "SYN", 3, 0);

        // Receive the response from the server
        recv(sock, buffer, 256, 0);

        // Check if the response is a SYN-ACK packet
        if (strstr(buffer, "SYN-ACK") != NULL) {
            // Print the open port number
            printf("Port %d is open\n", ntohs(server_addr.sin_port));
        }

        // Close the socket
        close(sock);
    }

    return 0;
}