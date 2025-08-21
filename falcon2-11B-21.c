//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_MSG_LEN 512

int main()
{
    int sockfd, new_sockfd, conn_fd, len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_MSG_LEN];
    char msg[] = "Hello, server!";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error: Failed to create socket\n");
        return -1;
    }

    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Failed to bind socket\n");
        return -1;
    }

    listen(sockfd, 5);
    conn_fd = accept(sockfd, (struct sockaddr *) &client_addr, &len);
    if (conn_fd == -1) {
        printf("Error: Failed to accept connection\n");
        return -1;
    }

    new_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (new_sockfd == -1) {
        printf("Error: Failed to create new socket\n");
        return -1;
    }

    bzero((char *) &client_addr, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(conn_fd);
    client_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(new_sockfd, (struct sockaddr *) &client_addr, sizeof(client_addr)) == -1) {
        printf("Error: Failed to connect to client\n");
        return -1;
    }

    len = send(new_sockfd, msg, strlen(msg), 0);
    if (len == -1) {
        printf("Error: Failed to send message\n");
        return -1;
    }

    close(new_sockfd);
    close(sockfd);

    return 0;
}