//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 110
#define USERNAME "username"
#define PASSWORD "password"

void die(const char *error) {
    perror(error);
    exit(EXIT_FAILURE);
}

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];
    char username[20] = USERNAME;
    char password[20] = PASSWORD;
    char response[BUFFER_SIZE];
    char *token;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        die("socket failed");
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        die("connect failed");
    }

    printf("Connected to POP3 server\n");

    while (1) {
        bzero(buffer, BUFFER_SIZE);
        bzero(response, BUFFER_SIZE);
        n = read(sockfd, buffer, BUFFER_SIZE);
        if (n < 0) {
            die("read failed");
        }

        printf("Received: %s", buffer);
        token = strtok(buffer, "\r\n");
        while (token!= NULL) {
            if (strncmp(token, "+OK", 4) == 0) {
                printf("Authentication successful\n");
                break;
            } else if (strncmp(token, "-ERR", 5) == 0) {
                printf("Authentication failed\n");
                close(sockfd);
                exit(EXIT_FAILURE);
            }
            token = strtok(NULL, "\r\n");
        }
    }

    close(sockfd);
    return 0;
}