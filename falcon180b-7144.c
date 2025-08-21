//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <sys/stat.h>

#define PORT 21
#define BUFF_SIZE 2048

int main(int argc, char *argv[]) {
    int sockfd, ret;
    struct sockaddr_in servaddr;
    char send_buffer[BUFF_SIZE], recv_buffer[BUFF_SIZE];

    if (argc!= 4) {
        printf("Usage:./ftp_client <IP_Address> <Username> <Password>\n");
        exit(0);
    }

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(0);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &servaddr.sin_addr);

    // Connect to server
    ret = connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (ret == -1) {
        printf("Error connecting to server\n");
        exit(0);
    }

    // Login to server
    sprintf(send_buffer, "USER %s\r\n", argv[2]);
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    sprintf(send_buffer, "PASS %s\r\n", argv[3]);
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    // Receive response from server
    memset(recv_buffer, 0, BUFF_SIZE);
    ret = recv(sockfd, recv_buffer, BUFF_SIZE, 0);
    if (ret <= 0) {
        printf("Error receiving response from server\n");
        exit(0);
    }

    printf("Response from server: %s", recv_buffer);

    // Close socket
    close(sockfd);

    return 0;
}