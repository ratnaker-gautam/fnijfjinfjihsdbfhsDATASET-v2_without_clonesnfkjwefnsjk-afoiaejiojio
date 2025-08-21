//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char send_buffer[100];
    char recv_buffer[100];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(80);
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    printf("Enter your message: ");
    fgets(send_buffer, sizeof(send_buffer), stdin);

    n = send(sockfd, send_buffer, strlen(send_buffer), 0);
    if (n < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    bzero(recv_buffer, sizeof(recv_buffer));
    n = recv(sockfd, recv_buffer, sizeof(recv_buffer), 0);
    if (n < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    printf("Server replied: %s\n", recv_buffer);

    close(sockfd);

    return 0;
}