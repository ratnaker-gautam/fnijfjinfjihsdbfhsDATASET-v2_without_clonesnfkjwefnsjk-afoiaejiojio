//Code Llama-13B DATASET v1.0 Category: Building a HTTP Client ; Style: immersive
// Building a HTTP Client in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    // Set the address and port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(1);
    }

    // Build the HTTP request
    char request[1024];
    sprintf(request, "GET / HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n");

    // Send the request
    if (send(sock, request, strlen(request), 0) < 0) {
        perror("Send failed");
        exit(1);
    }

    // Read the response
    char response[1024];
    if (recv(sock, response, sizeof(response), 0) < 0) {
        perror("Recv failed");
        exit(1);
    }

    // Print the response
    printf("%s\n", response);

    // Close the socket
    close(sock);

    return 0;
}