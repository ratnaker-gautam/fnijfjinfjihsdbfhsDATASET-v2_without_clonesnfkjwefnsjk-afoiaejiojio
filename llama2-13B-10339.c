//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sock, port, i;
    struct sockaddr_in server;
    char buffer[1024];

    if (argc < 2) {
        printf("Usage: %s <IP_ADDRESS>\n", argv[0]);
        return 1;
    }

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 2;
    }

    // Set IP address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(argv[1]);
    port = htons(PORT_RANGE);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect() failed");
        return 3;
    }

    // Send a request to the server
    send(sock, "Hello, server!", 13, 0);

    // Receive a response from the server
    recv(sock, buffer, 1024, 0);

    // Print the received response
    printf("Received response: %s\n", buffer);

    // Close the socket
    close(sock);

    // Scan all possible ports
    for (i = 1; i < PORT_RANGE; i++) {
        port = htons(i);
        server.sin_port = port;
        if (connect(sock, (struct sockaddr *)&server, sizeof(server)) >= 0) {
            send(sock, "Hello, server!", 13, 0);
            recv(sock, buffer, 1024, 0);
            printf("Port %d is open\n", ntohs(port));
        }
    }

    return 0;
}