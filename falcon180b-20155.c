//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define POP3_PORT 110
#define USERNAME "your_username"
#define PASSWORD "your_password"

int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    char buffer[BUFFER_SIZE];
    int n;
    char username[50] = USERNAME;
    char password[50] = PASSWORD;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    inet_pton(AF_INET, "pop3.example.com", &servaddr.sin_addr);
    servaddr.sin_port = htons(POP3_PORT);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    printf("Connected to server\n");

    send(sockfd, "USER ", 5, 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);

    printf("Server response: %s\n", buffer);

    send(sockfd, "PASS ", 5, 0);
    send(sockfd, password, strlen(password), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);

    printf("Server response: %s\n", buffer);

    send(sockfd, "STAT", 4, 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);

    printf("Server response: %s\n", buffer);

    send(sockfd, "LIST", 4, 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);

    printf("Server response: %s\n", buffer);

    send(sockfd, "RETR 1", 6, 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);

    printf("Server response: %s\n", buffer);

    while ((n = recv(sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
        printf("Received message: %s", buffer);
    }

    close(sockfd);

    return 0;
}