//Code Llama-13B DATASET v1.0 Category: Building a FTP Client ; Style: irregular
/*
 * FTP Client
 *
 * Usage: ./ftp_client <hostname> <username> <password>
 *
 * Example: ./ftp_client example.com user pass
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <hostname> <username> <password>\n", argv[0]);
        return 1;
    }

    char *hostname = argv[1];
    char *username = argv[2];
    char *password = argv[3];

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(21);
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    char buf[BUFSIZE];
    int n;

    n = snprintf(buf, BUFSIZE, "USER %s\r\n", username);
    if (send(sockfd, buf, n, 0) < 0) {
        perror("send");
        return 1;
    }

    n = snprintf(buf, BUFSIZE, "PASS %s\r\n", password);
    if (send(sockfd, buf, n, 0) < 0) {
        perror("send");
        return 1;
    }

    n = snprintf(buf, BUFSIZE, "SYST\r\n");
    if (send(sockfd, buf, n, 0) < 0) {
        perror("send");
        return 1;
    }

    n = recv(sockfd, buf, BUFSIZE, 0);
    if (n < 0) {
        perror("recv");
        return 1;
    }

    printf("%s\n", buf);

    n = snprintf(buf, BUFSIZE, "PASV\r\n");
    if (send(sockfd, buf, n, 0) < 0) {
        perror("send");
        return 1;
    }

    n = recv(sockfd, buf, BUFSIZE, 0);
    if (n < 0) {
        perror("recv");
        return 1;
    }

    printf("%s\n", buf);

    n = snprintf(buf, BUFSIZE, "TYPE I\r\n");
    if (send(sockfd, buf, n, 0) < 0) {
        perror("send");
        return 1;
    }

    n = snprintf(buf, BUFSIZE, "RETR %s\r\n", argv[4]);
    if (send(sockfd, buf, n, 0) < 0) {
        perror("send");
        return 1;
    }

    n = recv(sockfd, buf, BUFSIZE, 0);
    if (n < 0) {
        perror("recv");
        return 1;
    }

    printf("%s\n", buf);

    close(sockfd);

    return 0;
}