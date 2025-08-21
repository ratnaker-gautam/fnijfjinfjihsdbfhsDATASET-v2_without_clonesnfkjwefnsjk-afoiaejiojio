//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char sendbuffer[BUFFER_SIZE];
    char recvbuffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error: Unable to create socket\n");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    portno = 110;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(portno);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error: Unable to connect\n");
        exit(1);
    }

    printf("Connected to POP3 server\n");

    while (1) {
        printf("Enter command: ");
        fgets(sendbuffer, BUFFER_SIZE, stdin);
        send(sockfd, sendbuffer, strlen(sendbuffer), 0);

        bzero(recvbuffer, BUFFER_SIZE);
        n = recv(sockfd, recvbuffer, BUFFER_SIZE, 0);

        if (n <= 0) {
            printf("Error: Unable to receive data\n");
            exit(1);
        }

        printf("Received response: %s", recvbuffer);
    }

    close(sockfd);

    return 0;
}