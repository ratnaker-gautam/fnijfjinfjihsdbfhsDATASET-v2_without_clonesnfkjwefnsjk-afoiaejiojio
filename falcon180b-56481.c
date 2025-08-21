//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

#define BUF_SIZE 1024

struct sockaddr_in server_addr;
int sockfd;
char recv_buf[BUF_SIZE];

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        error_handling("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("connect failed");
    }

    send(sockfd, "GET / HTTP/1.1\r\nHost:\r\n\r\n", strlen("GET / HTTP/1.1\r\nHost:\r\n\r\n"), 0);

    memset(recv_buf, 0, BUF_SIZE);
    int bytes_received = recv(sockfd, recv_buf, BUF_SIZE, 0);
    if (bytes_received == -1) {
        error_handling("recv failed");
    }

    printf("Received response:\n%s", recv_buf);

    close(sockfd);
    return 0;
}