//Falcon2-11B DATASET v1.0 Category: Building a HTTP Client ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80
#define MAXLINE 4096

int main() {
    int sockfd, n;
    char buffer[MAXLINE];
    struct sockaddr_in server;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        fprintf(stderr, "Error: Failed to create socket\n");
        return 1;
    }

    // Set up server address struct
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1) {
        fprintf(stderr, "Error: Failed to connect\n");
        return 1;
    }

    // Send HTTP GET request
    sprintf(buffer, "GET / HTTP/1.1\r\nHost: example.com\r\n\r\n");
    n = write(sockfd, buffer, strlen(buffer));
    if (n == -1) {
        fprintf(stderr, "Error: Failed to write request\n");
        return 1;
    }

    // Read server response
    memset(buffer, 0, MAXLINE);
    n = read(sockfd, buffer, MAXLINE);
    if (n == -1) {
        fprintf(stderr, "Error: Failed to read response\n");
        return 1;
    }

    // Close socket
    close(sockfd);

    printf("Server response:\n%s\n", buffer);

    return 0;
}