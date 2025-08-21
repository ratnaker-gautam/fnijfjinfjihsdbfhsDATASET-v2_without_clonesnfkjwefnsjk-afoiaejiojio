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
    struct sockaddr_in server, client;
    char buffer[256];

    if (argc < 2) {
        printf("Usage: %s <IP address or hostname>\n", argv[0]);
        return 1;
    }

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        return 2;
    }

    // Set the IP address and port of the server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(argv[1]);
    server.sin_port = htons(80);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect failed");
        return 3;
    }

    // Loop through the port range and perform a SYN scan
    for (port = 1; port <= PORT_RANGE; port++) {
        // Set the client IP address and port
        client.sin_family = AF_INET;
        client.sin_addr.s_addr = server.sin_addr.s_addr;
        client.sin_port = htons(port);

        // Send a SYN packet to the server
        sendto(sock, "SYN", 3, 0, (struct sockaddr *)&client, sizeof(client));

        // Receive the response from the server
        recvfrom(sock, buffer, 256, 0, (struct sockaddr *)&client, sizeof(client));

        // Check if the port is open
        if (buffer[0] == 'O') {
            printf("Port %d is open\n", port);
        }
    }

    // Close the socket
    close(sock);

    return 0;
}