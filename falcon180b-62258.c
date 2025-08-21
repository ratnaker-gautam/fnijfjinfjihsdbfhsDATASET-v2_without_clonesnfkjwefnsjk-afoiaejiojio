//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER "localhost"
#define PORT 110
#define USER "username"
#define PASS "password"

#define MAX_COMMAND_LENGTH 512
#define MAX_RESPONSE_LENGTH 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[MAX_RESPONSE_LENGTH];
    char command[MAX_COMMAND_LENGTH];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    sprintf(command, "USER %s\r\n", USER);
    send(sockfd, command, strlen(command), 0);

    memset(buffer, 0, MAX_RESPONSE_LENGTH);
    n = recv(sockfd, buffer, MAX_RESPONSE_LENGTH, 0);
    if (n <= 0) {
        printf("Error receiving response\n");
        exit(1);
    }

    printf("Server response: %s", buffer);

    sprintf(command, "PASS %s\r\n", PASS);
    send(sockfd, command, strlen(command), 0);

    memset(buffer, 0, MAX_RESPONSE_LENGTH);
    n = recv(sockfd, buffer, MAX_RESPONSE_LENGTH, 0);
    if (n <= 0) {
        printf("Error receiving response\n");
        exit(1);
    }

    printf("Server response: %s", buffer);

    sprintf(command, "STAT\r\n");
    send(sockfd, command, strlen(command), 0);

    memset(buffer, 0, MAX_RESPONSE_LENGTH);
    n = recv(sockfd, buffer, MAX_RESPONSE_LENGTH, 0);
    if (n <= 0) {
        printf("Error receiving response\n");
        exit(1);
    }

    printf("Server response: %s", buffer);

    close(sockfd);
    return 0;
}