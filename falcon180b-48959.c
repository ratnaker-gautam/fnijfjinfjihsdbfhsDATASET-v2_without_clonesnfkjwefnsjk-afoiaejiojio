//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int n;

    // establish TCP connection
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(110);
    inet_pton(AF_INET, "localhost", &server_addr.sin_addr);

    // connect to POP3 server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // send USER command
    n = send(sockfd, "USER surrealist\r\n", strlen("USER surrealist\r\n"), 0);
    if (n < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    // send PASS command
    n = send(sockfd, "PASS dali\r\n", strlen("PASS dali\r\n"), 0);
    if (n < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    // receive POP3 server response
    n = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (n < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    printf("POP3 server response: %s", buffer);

    // close TCP connection
    close(sockfd);

    return 0;
}