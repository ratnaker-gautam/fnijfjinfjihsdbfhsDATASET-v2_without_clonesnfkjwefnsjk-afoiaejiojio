//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: imaginative
/*
 * Unique C Network Ping Test Example Program
 *
 * Imagine a world where you can test the reachability of a network
 * by using a simple command-line utility. This program allows you
 * to ping a host and receive a response, displaying the result
 * in a visually appealing way.
 *
 * Usage: ping [host]
 *
 * Example: ping google.com
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s [host]\n", argv[0]);
        return 1;
    }

    char *host = argv[1];
    char buf[BUFSIZE];
    struct sockaddr_in addr;
    int sock;

    // Create a socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        return 1;
    }

    // Set up the address struct
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, host, &addr.sin_addr) <= 0) {
        printf("Invalid host: %s\n", host);
        return 1;
    }

    // Connect to the host
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Send a test packet
    if (send(sock, "Hello, World!", 13, 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the response
    if (recv(sock, buf, BUFSIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Print the response
    printf("Received: %s\n", buf);

    // Close the socket
    close(sock);

    return 0;
}