//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
    int sock, port;
    struct sockaddr_in server_addr;
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Set the port range to scan
    port = 0;
    while (port < PORT_RANGE) {
        // Create a server address with the current port
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

        // Connect to the server
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connect() failed");
            continue;
        }

        // Send a SYN packet to the server
        send(sock, "SYN", 3, 0);

        // Receive the response packet from the server
        recv(sock, buffer, 256, 0);

        // Check if the response is a SYN-ACK packet
        if (buffer[0] == 'S' && buffer[1] == 'Y' && buffer[2] == 'N' && buffer[3] == 'A' && buffer[4] == 'CK') {
            // Print the open port
            printf("Port %d is open\n", ntohs(server_addr.sin_port));
        }

        // Close the connection
        close(sock);

        // Increment the port
        port++;
    }

    // Close the socket
    close(sock);

    return 0;
}