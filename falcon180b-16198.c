//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 110

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char *username = "username";
    char *password = "password";
    char *command = "STAT\r\n";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Failed to create socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Failed to connect to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    write(sockfd, username, strlen(username));
    write(sockfd, "\r\n", 2);

    if ((n = read(sockfd, buffer, BUFFER_SIZE)) <= 0) {
        printf("Failed to read response\n");
        exit(1);
    }

    printf("Received response: %s\n", buffer);

    write(sockfd, password, strlen(password));
    write(sockfd, "\r\n", 2);

    if ((n = read(sockfd, buffer, BUFFER_SIZE)) <= 0) {
        printf("Failed to read response\n");
        exit(1);
    }

    printf("Received response: %s\n", buffer);

    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2);

    if ((n = read(sockfd, buffer, BUFFER_SIZE)) <= 0) {
        printf("Failed to read response\n");
        exit(1);
    }

    printf("Received response: %s\n", buffer);

    close(sockfd);
    return 0;
}