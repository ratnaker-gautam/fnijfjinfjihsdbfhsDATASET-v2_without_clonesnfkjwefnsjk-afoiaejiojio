//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int length;

    if (argc < 2) {
        printf("Error: Please provide a server IP address.\n");
        return 1;
    }

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error: Failed to create socket.\n");
        return 1;
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Failed to connect to server.\n");
        return 1;
    }

    // Send request
    sprintf(buffer, "GET / HTTP/1.1\r\nHost: %s\r\nConnection: Close\r\n\r\n", argv[1]);
    send(sock, buffer, strlen(buffer), 0);

    // Receive response
    length = recv(sock, buffer, BUFFER_SIZE, 0);
    if (length == -1) {
        printf("Error: Failed to receive response.\n");
        return 1;
    } else if (length == 0) {
        printf("Error: Server did not respond.\n");
        return 1;
    }

    // Close socket
    close(sock);

    // Print response
    printf("Response:\n%s", buffer);

    return 0;
}