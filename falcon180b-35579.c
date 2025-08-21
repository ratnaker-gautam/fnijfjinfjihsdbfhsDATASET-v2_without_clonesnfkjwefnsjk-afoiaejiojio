//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 110
#define USERNAME "your_username"
#define PASSWORD "your_password"

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char username[100] = USERNAME;
    char password[100] = PASSWORD;
    char response[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("localhost");

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    // Send USER command
    strcpy(buffer, "USER ");
    strcat(buffer, username);
    strcat(buffer, "\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // Send PASS command
    strcpy(buffer, "PASS ");
    strcat(buffer, password);
    strcat(buffer, "\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive server response
    n = recv(sockfd, response, BUFFER_SIZE, 0);
    if (n <= 0) {
        printf("Error receiving server response\n");
        exit(1);
    }

    printf("Server response: %s", response);

    // Send STAT command
    strcpy(buffer, "STAT\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive server response
    n = recv(sockfd, response, BUFFER_SIZE, 0);
    if (n <= 0) {
        printf("Error receiving server response\n");
        exit(1);
    }

    printf("Server response: %s", response);

    // Close socket
    close(sockfd);

    return 0;
}