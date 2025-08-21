//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX 1024

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char send_data[MAX], recv_data[MAX];
    int s_len, c_len;
    int valread;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("socket creation failed\n");
        exit(0);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(0);
    }

    listen(sockfd, 5);

    while (1) {
        printf("waiting for connection...\n");
        s_len = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, &s_len);
        if (newsockfd < 0) {
            printf("connection failed\n");
            exit(0);
        }
        printf("connection established with %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
        send(newsockfd, "Welcome to the server", strlen("Welcome to the server"), 0);
        while (1) {
            bzero(recv_data, MAX);
            valread = read(newsockfd, recv_data, MAX);
            if (valread <= 0) {
                printf("disconnected\n");
                close(newsockfd);
                break;
            }
            printf("Received message: %s\n", recv_data);
            send(newsockfd, recv_data, strlen(recv_data), 0);
        }
        close(newsockfd);
    }

    return 0;
}