//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define SERVER_ADDRESS "127.0.0.1"
#define SERVER_PORT 8080

int main() {
    int sockfd, n;
    struct sockaddr_in server_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];
    char *method = "GET";
    char *path = "/";
    char *version = "HTTP/1.1";

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket.\n");
        exit(1);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDRESS, &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server.\n");
        exit(1);
    }

    // Send HTTP request
    sprintf(send_buffer, "%s %s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", method, path, SERVER_ADDRESS);
    n = send(sockfd, send_buffer, strlen(send_buffer), 0);
    if (n == -1) {
        printf("Error sending request.\n");
        exit(1);
    }

    // Receive HTTP response
    n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    if (n == -1) {
        printf("Error receiving response.\n");
        exit(1);
    }

    // Close socket
    close(sockfd);

    // Print HTTP response
    printf("HTTP response:\n%s\n", recv_buffer);

    return 0;
}