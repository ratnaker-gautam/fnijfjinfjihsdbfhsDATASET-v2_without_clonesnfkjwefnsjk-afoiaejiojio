//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER_PORT 110
#define MAX_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[MAX_SIZE];
    char *username = "username";
    char *password = "password";
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(SERVER_PORT);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to POP3 server\n");

    while (1) {
        printf("Enter command: ");
        fgets(buffer, MAX_SIZE, stdin);

        if (strcasecmp(buffer, "USER") == 0) {
            sprintf(buffer, "USER %s\r\n", username);
        } else if (strcasecmp(buffer, "PASS") == 0) {
            sprintf(buffer, "PASS %s\r\n", password);
        } else if (strcasecmp(buffer, "QUIT") == 0) {
            sprintf(buffer, "QUIT\r\n");
        }

        n = send(sockfd, buffer, strlen(buffer), 0);

        if (n == -1) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        memset(buffer, 0, sizeof(buffer));
        n = recv(sockfd, buffer, MAX_SIZE, 0);

        if (n <= 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        printf("Received: %s", buffer);
    }

    close(sockfd);

    return 0;
}