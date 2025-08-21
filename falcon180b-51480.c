//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sockfd;
    struct sockaddr_in serv_addr;
    char senddata[1025];
    char recvdata[1025];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error: socket creation failed\n");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error: connection failed\n");
        exit(EXIT_FAILURE);
    }

    printf("Connected to server\n");

    while (1) {
        memset(senddata, 0, sizeof(senddata));
        printf("Enter message: ");
        fgets(senddata, sizeof(senddata), stdin);

        if (send(sockfd, senddata, strlen(senddata), 0) < 0) {
            printf("Error: send failed\n");
            exit(EXIT_FAILURE);
        }

        memset(recvdata, 0, sizeof(recvdata));
        if (recv(sockfd, recvdata, sizeof(recvdata), 0) < 0) {
            printf("Error: recv failed\n");
            exit(EXIT_FAILURE);
        }

        printf("Server response: %s\n", recvdata);
    }

    close(sockfd);
    return 0;
}