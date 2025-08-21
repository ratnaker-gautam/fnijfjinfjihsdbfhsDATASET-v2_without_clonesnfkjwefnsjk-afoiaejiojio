//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sock = 0;
    struct sockaddr_in server_addr;
    char buffer[256];
    int port, i;

    // Check if the user provided any arguments
    if (argc < 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return 2;
    }

    // Set the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    server_addr.sin_port = htons(0);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sock);
        return 3;
    }

    // Send a SYN packet to the server to initiate the handshake
    send(sock, "SYN", 3, 0);

    // Receive the server's response
    recv(sock, buffer, 256, 0);

    // Parse the server's response
    port = ntohs(buffer);

    // Close the socket
    close(sock);

    // Print the open ports
    printf("Ports open on %s:\n", argv[1]);
    for (i = 1; i < PORT_RANGE; i++) {
        if (port == i) {
            printf("%d\n", i);
        }
    }

    return 0;
}