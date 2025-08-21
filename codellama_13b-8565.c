//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: Alan Turing
// Network Ping Test Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
    // Check for arguments
    if (argc != 2) {
        printf("Usage: %s <host>\n", argv[0]);
        return 1;
    }

    // Get hostname and port
    char *hostname = argv[1];
    char *port = "80";

    // Create socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // Set up address structure
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Send ping request
    char *request = "GET / HTTP/1.1\r\nHost: localhost\r\n\r\n";
    send(sock, request, strlen(request), 0);

    // Receive response
    char response[1024];
    int bytes_recv = recv(sock, response, sizeof(response), 0);
    if (bytes_recv < 0) {
        perror("recv");
        return 1;
    }

    // Print response
    printf("%s", response);

    // Close socket
    close(sock);

    return 0;
}