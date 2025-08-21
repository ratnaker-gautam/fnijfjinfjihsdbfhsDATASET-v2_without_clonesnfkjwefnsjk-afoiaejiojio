//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int n;

    if (argc!= 4) {
        printf("Usage: %s <server_address> <username> <password>\n", argv[0]);
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(110);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect failed");
        return 1;
    }

    printf("Connected to %s\n", argv[1]);

    if (POP3_login(sockfd, argv[2], argv[3]) == -1) {
        printf("Login failed\n");
        return 1;
    }

    printf("Login successful\n");

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        n = read(sockfd, buffer, BUFFER_SIZE);
        if (n <= 0) {
            break;
        }
        printf("%s", buffer);
    }

    close(sockfd);
    return 0;
}

int POP3_login(int sockfd, char *username, char *password) {
    char buffer[BUFFER_SIZE];
    int n;

    sprintf(buffer, "USER %s\r\n", username);
    write(sockfd, buffer, strlen(buffer));

    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n <= 0) {
        return -1;
    }

    if (strncmp(buffer, "+OK", 3)!= 0) {
        return -1;
    }

    sprintf(buffer, "PASS %s\r\n", password);
    write(sockfd, buffer, strlen(buffer));

    n = read(sockfd, buffer, BUFFER_SIZE);
    if (n <= 0) {
        return -1;
    }

    if (strncmp(buffer, "+OK", 3)!= 0) {
        return -1;
    }

    return 0;
}