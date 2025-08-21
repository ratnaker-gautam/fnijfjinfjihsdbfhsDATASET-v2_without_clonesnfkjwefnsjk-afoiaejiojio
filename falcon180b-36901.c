//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define BUF_SIZE 1024
#define USER "anonymous"
#define PASS "anonymous@example.com"

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_buffer[BUF_SIZE];
    char recv_buffer[BUF_SIZE];
    int n;

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "ftp.example.com", &server_addr.sin_addr);

    // connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // send USER command
    sprintf(send_buffer, "USER %s\r\n", USER);
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    // send PASS command
    sprintf(send_buffer, "PASS %s\r\n", PASS);
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    // send PASV command
    sprintf(send_buffer, "PASV\r\n");
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    // receive server response
    n = recv(sockfd, recv_buffer, BUF_SIZE, 0);
    if (n <= 0) {
        printf("Error receiving server response\n");
        exit(1);
    }

    // parse server response
    printf("Server response: %s", recv_buffer);

    // close socket
    close(sockfd);

    return 0;
}