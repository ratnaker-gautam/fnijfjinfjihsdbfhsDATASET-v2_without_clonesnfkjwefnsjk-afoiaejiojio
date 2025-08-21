//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <resolv.h>
#include <string.h>

#define RCV_BUF_SIZE 8192

int main(int argc, char **argv) {
    char *hostname = "imap.example.com";
    int port = 143;
    char *username = "username";
    char *password = "password";

    struct sockaddr_in server_addr;
    int sockfd;
    char recv_buf[RCV_BUF_SIZE];
    int recv_len;

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_aton(hostname, &server_addr.sin_addr) == 0) {
        perror("inet_aton");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Receive the welcome message from the server
    recv_len = recv(sockfd, recv_buf, RCV_BUF_SIZE, 0);
    if (recv_len < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    printf("%s", recv_buf);

    // Send the login command
    sprintf(recv_buf, "A001 LOGIN %s %s\r\n", username, password);
    if (send(sockfd, recv_buf, strlen(recv_buf), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response to the login command
    recv_len = recv(sockfd, recv_buf, RCV_BUF_SIZE, 0);
    if (recv_len < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    printf("%s", recv_buf);

    // Send the LIST command
    sprintf(recv_buf, "A002 LIST \"\"\r\n");
    if (send(sockfd, recv_buf, strlen(recv_buf), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response to the LIST command
    recv_len = recv(sockfd, recv_buf, RCV_BUF_SIZE, 0);
    if (recv_len < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    printf("%s", recv_buf);

    // Send the QUIT command
    sprintf(recv_buf, "A003 QUIT\r\n");
    if (send(sockfd, recv_buf, strlen(recv_buf), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(sockfd);

    return 0;
}