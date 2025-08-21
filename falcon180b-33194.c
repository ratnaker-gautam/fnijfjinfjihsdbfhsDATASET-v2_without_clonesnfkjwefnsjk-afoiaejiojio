//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 21
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buffer[BUFFER_SIZE], recv_buffer[BUFFER_SIZE];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to server\n");

    char *username = "anonymous";
    char *password = "anonymous@example.com";

    send(sockfd, "USER ", 5, 0);
    send(sockfd, username, strlen(username), 0);
    send(sockfd, "\r\n", 2, 0);

    recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    printf("Server response: %s", recv_buffer);

    send(sockfd, "PASS ", 5, 0);
    send(sockfd, password, strlen(password), 0);
    send(sockfd, "\r\n", 2, 0);

    recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    printf("Server response: %s", recv_buffer);

    char command[BUFFER_SIZE];
    while (fgets(command, BUFFER_SIZE, stdin)) {
        send(sockfd, command, strlen(command), 0);
        memset(recv_buffer, '\0', BUFFER_SIZE);
        recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
        printf("Server response: %s", recv_buffer);
    }

    close(sockfd);
    return 0;
}