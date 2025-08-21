//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define MAX_LINE_LEN 1024
#define SERVER_NAME "localhost"

int main(void) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[MAX_LINE_LEN];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Connect to server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_NAME, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Login to server
    sprintf(buffer, "USER anonymous\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    sprintf(buffer, "PASS anonymous\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // Change directory
    sprintf(buffer, "CWD /\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // List files
    sprintf(buffer, "LIST\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // Read response from server
    memset(buffer, 0, MAX_LINE_LEN);
    int bytes_read = recv(sockfd, buffer, MAX_LINE_LEN, 0);
    if (bytes_read == -1) {
        printf("Error reading from server\n");
        exit(1);
    } else {
        printf("Server response:\n%s", buffer);
    }

    // Close socket
    close(sockfd);

    return 0;
}