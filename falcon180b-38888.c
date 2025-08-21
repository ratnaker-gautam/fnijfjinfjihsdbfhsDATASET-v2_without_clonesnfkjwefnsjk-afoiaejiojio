//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define MAX_LINE 1024
#define USER "anonymous"
#define PASS "anonymous@example.com"

int main(int argc, char *argv[]) {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char sendline[MAX_LINE], recvline[MAX_LINE];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    send(sockfd, USER, strlen(USER), 0);
    send(sockfd, PASS, strlen(PASS), 0);

    while (1) {
        bzero(recvline, sizeof(recvline));
        if ((n = recv(sockfd, recvline, MAX_LINE, 0)) < 0) {
            printf("Error receiving data\n");
            exit(1);
        }
        recvline[n] = '\0';
        printf("%s", recvline);

        if (strstr(recvline, "230")!= NULL) {
            break;
        }
    }

    close(sockfd);
    return 0;
}