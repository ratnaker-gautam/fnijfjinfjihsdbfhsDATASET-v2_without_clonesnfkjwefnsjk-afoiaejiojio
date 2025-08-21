//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define BUFFER_SIZE 1024

void main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char sendbuffer[BUFFER_SIZE];
    char recvbuffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error in socket creation\n");
        exit(0);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error in connecting to server\n");
        exit(0);
    }

    printf("Connected to server\n");

    char* username = "anonymous";
    char* password = "anonymous@example.com";

    sprintf(sendbuffer, "USER %s\r\n", username);
    send(sockfd, sendbuffer, strlen(sendbuffer), 0);

    sprintf(sendbuffer, "PASS %s\r\n", password);
    send(sockfd, sendbuffer, strlen(sendbuffer), 0);

    while (1) {
        bzero(recvbuffer, BUFFER_SIZE);
        n = recv(sockfd, recvbuffer, BUFFER_SIZE, 0);

        if (n <= 0) {
            printf("Disconnected from server\n");
            break;
        }

        printf("%s", recvbuffer);
    }

    close(sockfd);
}