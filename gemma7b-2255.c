//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define PORT 8080
#define HOST "localhost"

int main() {
    int sockfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char buf[1024];
    int recv_len, send_len, i, j, k;
    time_t t;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    servaddr.sin_port = htons(PORT);
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(HOST);

    // Bind socket
    bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    // Listen for connections
    connfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);

    // Receive data
    recv_len = recv(connfd, buf, 1024, 0);

    // Send data
    send_len = send(connfd, buf, recv_len, 0);

    // Close connections
    close(connfd);
    close(sockfd);

    // Time measurement
    t = time(NULL);
    printf("Time taken for transaction: %ld seconds\n", (int)t);

    // Print received data
    printf("Received data: \n");
    for (i = 0; i < recv_len; i++) {
        printf("%c ", buf[i]);
    }

    return 0;
}