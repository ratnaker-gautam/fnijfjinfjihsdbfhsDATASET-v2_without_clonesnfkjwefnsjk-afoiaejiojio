//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 21
#define BUFFER_SIZE 1024
#define USERNAME "anonymous"
#define PASSWORD "anonymous@example.com"

void main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char username[100];
    char password[100];

    strcpy(username, USERNAME);
    strcpy(password, PASSWORD);

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    // Login
    send(sockfd, "USER ", 5, 0);
    send(sockfd, username, strlen(username), 0);
    send(sockfd, "\r\n", 2, 0);

    char *p = buffer;
    while ((recv(sockfd, p, BUFFER_SIZE, 0)) > 0) {
        printf("%s", p);
        p += strlen(p);
    }

    send(sockfd, "PASS ", 5, 0);
    send(sockfd, password, strlen(password), 0);
    send(sockfd, "\r\n", 2, 0);

    while ((recv(sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
        printf("%s", buffer);
    }

    // Change directory
    send(sockfd, "CWD ", 4, 0);
    send(sockfd, "/", 1, 0);
    send(sockfd, "\r\n", 2, 0);

    while ((recv(sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
        printf("%s", buffer);
    }

    // Get file list
    send(sockfd, "LIST", 5, 0);
    send(sockfd, "\r\n", 2, 0);

    while ((recv(sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
        printf("%s", buffer);
    }

    // Close connection
    close(sockfd);
}