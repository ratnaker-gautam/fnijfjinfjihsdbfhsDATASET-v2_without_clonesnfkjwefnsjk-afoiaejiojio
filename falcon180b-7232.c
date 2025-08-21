//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define SERVER "localhost"
#define PORT 110
#define BUFFERSIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buff[BUFFERSIZE], recv_buff[BUFFERSIZE];
    char *user = "username";
    char *pass = "password";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    sprintf(send_buff, "USER %s\r\n", user);
    if (send(sockfd, send_buff, strlen(send_buff), 0) < 0) {
        printf("Error sending username\n");
        exit(1);
    }

    sprintf(send_buff, "PASS %s\r\n", pass);
    if (send(sockfd, send_buff, strlen(send_buff), 0) < 0) {
        printf("Error sending password\n");
        exit(1);
    }

    while (1) {
        memset(recv_buff, 0, BUFFERSIZE);
        n = recv(sockfd, recv_buff, BUFFERSIZE, 0);
        if (n <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("%s", recv_buff);
    }

    close(sockfd);
    return 0;
}