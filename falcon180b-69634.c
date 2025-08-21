//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_LINE 1024
#define HTTP_PORT 80

int main(int argc, char* argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char request[MAX_LINE];
    char response[MAX_LINE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(HTTP_PORT);

    // Connect to server
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send GET request
    sprintf(request, "GET / HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", argv[1]);
    send(sock, request, strlen(request), 0);

    // Receive response
    memset(response, 0, MAX_LINE);
    int bytes_received = recv(sock, response, MAX_LINE, 0);
    if (bytes_received <= 0) {
        printf("Error receiving response\n");
        exit(1);
    }

    // Print response
    printf("HTTP Response:\n%s", response);

    // Close socket
    close(sock);
    return 0;
}