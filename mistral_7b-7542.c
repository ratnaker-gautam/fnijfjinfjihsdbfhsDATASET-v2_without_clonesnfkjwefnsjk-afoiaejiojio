//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(char *message) {
    fputs(message, stderr);
    fputc('\n', stderr);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, new_sockfd, recv_size;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];

    if (argc != 2) {
        fprintf(stderr, "Usage : %s <IP>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        error_handling("Error opening socket\n");
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        error_handling("Error connecting to the server\n");
    }

    printf("Connected to the server\n");

    while (1) {
        fputs("Input message to send to server : ", stdout);
        fgets(buffer, BUFFER_SIZE, stdin);

        if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
            error_handling("Error sending the message to the server\n");
        }

        recv_size = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (recv_size == 0) {
            printf("The client is offline\n");
            break;
        }

        printf("Message from the server : %s", buffer);
    }

    close(sockfd);

    return 0;
}