//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define PORT 21
#define BUFFER_SIZE 1000
#define USERNAME "anonymous"
#define PASSWORD "anonymous@example.com"

void ftp_client(int sockfd);

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    ftp_client(sockfd);

    close(sockfd);
    return 0;
}

void ftp_client(int sockfd) {
    char buffer[BUFFER_SIZE];
    char command[BUFFER_SIZE];

    printf("Connected to FTP server\n");

    send(sockfd, "USER anonymous\r\n", strlen("USER anonymous\r\n"), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);

    send(sockfd, "PASS anonymous@example.com\r\n", strlen("PASS anonymous@example.com\r\n"), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);

    printf("Logged in as anonymous\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, BUFFER_SIZE, stdin);

        if (strcmp(command, "exit") == 0) {
            break;
        }

        send(sockfd, command, strlen(command), 0);
        recv(sockfd, buffer, BUFFER_SIZE, 0);

        printf("%s", buffer);
    }
}