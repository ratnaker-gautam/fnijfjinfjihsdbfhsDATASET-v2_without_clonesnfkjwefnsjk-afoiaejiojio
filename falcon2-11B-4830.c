//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <arpa/inet.h>

#define PORT 21
#define BUF_SIZE 1024

int main() {
    struct sockaddr_in server_addr;
    int sockfd, optval = 1;
    char recvbuf[BUF_SIZE], sendbuf[BUF_SIZE], file_name[BUF_SIZE], file_path[BUF_SIZE];
    int n;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &(server_addr.sin_addr)) <= 0) {
        perror("Invalid address/ Address not supported");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &optval, sizeof(int)) < 0) {
        perror("setsockopt error");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    printf("FTP client connected to server\n");

    printf("Enter the file to download: ");
    fgets(file_name, BUF_SIZE, stdin);

    printf("Enter the path to save the file: ");
    fgets(file_path, BUF_SIZE, stdin);

    sprintf(sendbuf, "RETR %s\r\n", file_name);
    if (send(sockfd, sendbuf, strlen(sendbuf), 0) < 0) {
        perror("Send failed");
        exit(EXIT_FAILURE);
    }

    if (recv(sockfd, recvbuf, BUF_SIZE, 0) < 0) {
        perror("Receive failed");
        exit(EXIT_FAILURE);
    }

    printf("Received: %s\n", recvbuf);

    if (recv(sockfd, recvbuf, BUF_SIZE, 0) < 0) {
        perror("Receive failed");
        exit(EXIT_FAILURE);
    }

    printf("Received: %s\n", recvbuf);

    sprintf(sendbuf, "STOR %s\r\n", file_path);
    if (send(sockfd, sendbuf, strlen(sendbuf), 0) < 0) {
        perror("Send failed");
        exit(EXIT_FAILURE);
    }

    if (recv(sockfd, recvbuf, BUF_SIZE, 0) < 0) {
        perror("Receive failed");
        exit(EXIT_FAILURE);
    }

    printf("Received: %s\n", recvbuf);

    if (recv(sockfd, recvbuf, BUF_SIZE, 0) < 0) {
        perror("Receive failed");
        exit(EXIT_FAILURE);
    }

    printf("Received: %s\n", recvbuf);

    printf("File download complete!\n");

    close(sockfd);

    return 0;
}