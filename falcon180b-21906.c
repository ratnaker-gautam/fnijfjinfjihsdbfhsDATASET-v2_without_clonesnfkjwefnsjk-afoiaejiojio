//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUF_SIZE 1024

int main(int argc, char **argv) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buf[BUF_SIZE], recv_buf[BUF_SIZE];
    int portno = 110;
    char *host = "localhost";

    printf("POP3 Client\n");

    if (argc > 1) {
        host = argv[1];
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    inet_pton(AF_INET, host, &serv_addr.sin_addr);
    serv_addr.sin_port = htons(portno);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        return 1;
    }

    printf("Connected to server\n");

    while (1) {
        memset(send_buf, 0, BUF_SIZE);
        memset(recv_buf, 0, BUF_SIZE);

        printf("Enter command: ");
        fgets(send_buf, BUF_SIZE, stdin);

        if (send(sockfd, send_buf, strlen(send_buf), 0) < 0) {
            printf("Error sending command\n");
            return 1;
        }

        n = recv(sockfd, recv_buf, BUF_SIZE, 0);
        if (n < 0) {
            printf("Error receiving response\n");
            return 1;
        }

        printf("Response: %s\n", recv_buf);
    }

    close(sockfd);
    return 0;
}