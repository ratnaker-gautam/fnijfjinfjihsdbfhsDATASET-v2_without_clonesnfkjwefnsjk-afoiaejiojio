//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock, port;
    struct sockaddr_in server_addr;
    char *host_name = "localhost";

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set the socket address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(host_name);
    server_addr.sin_port = htons(0); // random port

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Start the port scanning
    for (port = 1; port <= PORT_RANGE; port++) {
        // Send a SYN packet to the server
        send(sock, "SYN", 3, MSG_CONFIRM);

        // Wait for the server's response
        char buffer[1024];
        recv(sock, buffer, 1024, 0);

        // Check if the server responded with a SYN-ACK packet
        if (buffer[0] == 'S' && buffer[1] == 'Y' && buffer[2] == 'N' && buffer[3] == 'A' && buffer[4] == 'K') {
            // Found a open port!
            printf("Port %d is open\n", ntohs(server_addr.sin_port));
        }
    }

    // Close the socket
    close(sock);

    return 0;
}