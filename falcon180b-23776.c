//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define SERVER "localhost"
#define PORT 21
#define USERNAME "username"
#define PASSWORD "password"
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char sendbuffer[1024];
    char recvbuffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    portno = PORT;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    inet_pton(AF_INET, SERVER, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    strcpy(sendbuffer, "USER ");
    strcat(sendbuffer, USERNAME);
    strcat(sendbuffer, "\r\n");

    if (send(sockfd, sendbuffer, strlen(sendbuffer), 0) < 0) {
        printf("Error sending username\n");
        exit(1);
    }

    strcpy(sendbuffer, "PASS ");
    strcat(sendbuffer, PASSWORD);
    strcat(sendbuffer, "\r\n");

    if (send(sockfd, sendbuffer, strlen(sendbuffer), 0) < 0) {
        printf("Error sending password\n");
        exit(1);
    }

    strcpy(sendbuffer, "PWD\r\n");

    if (send(sockfd, sendbuffer, strlen(sendbuffer), 0) < 0) {
        printf("Error sending password\n");
        exit(1);
    }

    while (1) {
        bzero(recvbuffer, sizeof(recvbuffer));
        n = recv(sockfd, recvbuffer, BUFFER_SIZE, 0);

        if (n <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("%s", recvbuffer);
    }

    close(sockfd);

    return 0;
}