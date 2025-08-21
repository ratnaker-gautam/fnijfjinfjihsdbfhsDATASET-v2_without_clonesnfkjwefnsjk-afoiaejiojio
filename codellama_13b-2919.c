//Code Llama-13B DATASET v1.0 Category: Networking ; Style: unmistakable
/*
 * C Networking Example Program
 *
 * This program establishes a connection to a remote server, sends a
 * request, and receives a response.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return 1;
    }

    // Send a request to the server
    char request[] = "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n";
    if (send(sock, request, strlen(request), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response from the server
    char response[1024];
    if (recv(sock, response, 1024, 0) == -1) {
        perror("recv");
        return 1;
    }

    // Print the response
    printf("Response: %s\n", response);

    // Close the socket
    close(sock);

    return 0;
}