//Code Llama-13B DATASET v1.0 Category: Website Uptime Monitor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 80
#define HOST "www.example.com"

int main() {
    int sock, valread;
    struct sockaddr_in server;
    struct hostent *server_host;
    char buffer[256];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Failed to create socket");
        return 1;
    }

    // Setup server address
    server.sin_addr.s_addr = inet_addr(HOST);
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    // Connect to server
    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("Failed to connect to server");
        return 1;
    }

    // Send request to server
    char request[] = "GET / HTTP/1.1\r\nHost: www.example.com\r\n\r\n";
    send(sock, request, strlen(request), 0);

    // Receive response from server
    valread = read(sock, buffer, 256);
    if (valread < 0) {
        perror("Failed to read from socket");
        return 1;
    }

    // Print response
    printf("Response: %s\n", buffer);

    // Close socket
    close(sock);

    return 0;
}