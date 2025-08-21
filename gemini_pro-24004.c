//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define FTP_PORT 21
#define MAX_BUF_SIZE 1024

int main(int argc, char **argv) {
    if (argc != 4) {
        printf("Usage: %s <hostname> <username> <password>\n", argv[0]);
        return 1;
    }

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Connect to the FTP server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(FTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        close(sockfd);
        return 1;
    }

    // Send the username and password
    char buf[MAX_BUF_SIZE];
    sprintf(buf, "USER %s\r\n", argv[2]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return 1;
    }

    if (recv(sockfd, buf, MAX_BUF_SIZE, 0) == -1) {
        perror("recv");
        close(sockfd);
        return 1;
    }

    sprintf(buf, "PASS %s\r\n", argv[3]);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return 1;
    }

    if (recv(sockfd, buf, MAX_BUF_SIZE, 0) == -1) {
        perror("recv");
        close(sockfd);
        return 1;
    }

    // List the files in the current directory
    sprintf(buf, "LIST\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        close(sockfd);
        return 1;
    }

    if (recv(sockfd, buf, MAX_BUF_SIZE, 0) == -1) {
        perror("recv");
        close(sockfd);
        return 1;
    }

    printf("%s", buf);

    // Close the socket
    close(sockfd);

    return 0;
}