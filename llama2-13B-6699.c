//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define IP_ADDRESS "192.168.1.100"

int main(void) {
    int sock, port;
    struct sockaddr_in server_addr;
    char buffer[1024];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(IP_ADDRESS);
    server_addr.sin_port = htons(1234);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send a request to the server
    send(sock, "Hello, server!", 13, 0);

    // Receive a response from the server
    recv(sock, buffer, 1024, 0);

    // Print the response
    printf("Received message: %s\n", buffer);

    // Close the socket
    close(sock);

    // Scan for open ports on the server
    for (port = 1; port < PORT_RANGE; port++) {
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket failed");
            continue;
        }

        server_addr.sin_port = htons(port);
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connect failed");
            close(sock);
            continue;
        }

        send(sock, "Hello, server!", 13, 0);
        recv(sock, buffer, 1024, 0);
        printf("Port %d is open\n", port);
        close(sock);
    }

    return 0;
}