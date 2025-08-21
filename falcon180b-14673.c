//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 21
#define MAX_COMMAND_LENGTH 1024
#define BUFFER_SIZE 1024

int main() {
    int sockfd, ret;
    struct sockaddr_in serv_addr;
    char recv_buffer[BUFFER_SIZE];
    char command[MAX_COMMAND_LENGTH];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error opening socket\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    ret = connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (ret == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        send(sockfd, command, strlen(command), 0);

        memset(recv_buffer, 0, BUFFER_SIZE);
        ret = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
        if (ret == 0) {
            printf("Server disconnected\n");
            exit(1);
        } else if (ret == -1) {
            printf("Error receiving data from server\n");
            exit(1);
        }

        printf("%s", recv_buffer);
    }

    close(sockfd);
    return 0;
}