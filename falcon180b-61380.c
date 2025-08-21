//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>

#define PORT 21
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, server_socket;
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE];
    int bytes_received;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        memset(buffer, 0, BUF_SIZE);
        printf("Enter command: ");
        fgets(buffer, BUF_SIZE, stdin);

        if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
            printf("Error sending command\n");
            exit(1);
        }

        bytes_received = recv(sockfd, buffer, BUF_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Error receiving response\n");
            exit(1);
        }

        printf("Response: %s", buffer);
    }

    close(sockfd);
    return 0;
}