//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void)
{
    int sock, port, i;
    struct sockaddr_in server_addr;
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 1;
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(0);

    // Bind the socket to the address and port
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock, 3);

    // Scan for available ports
    for (i = 0; i < PORT_RANGE; i++) {
        port = htons(i + 1);
        server_addr.sin_port = port;

        // Connect to the port
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket creation failed");
            continue;
        }

        // Send a SYN packet to the port
        sendto(sock, "SYN", 3, 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

        // Receive the SYN-ACK packet
        recvfrom(sock, buffer, 256, 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

        // Check if the port is open
        if (buffer[0] == '1' && buffer[1] == 'A') {
            printf("Port %d is open\n", ntohs(port));
        }

        // Close the socket
        close(sock);
    }

    return 0;
}