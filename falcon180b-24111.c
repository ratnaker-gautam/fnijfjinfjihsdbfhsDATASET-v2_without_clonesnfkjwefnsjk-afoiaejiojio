//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <ctype.h>

#define PORT 21
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];

    if (argc!= 4) {
        printf("Usage:./ftp_client <IP address> <username> <password>\n");
        exit(0);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error: Socket creation failed\n");
        exit(0);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        printf("Error: Connection failed\n");
        exit(0);
    }

    printf("Connected to server\n");

    sprintf(send_buffer, "USER %s\r\n", argv[2]);
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    if (recv(sockfd, recv_buffer, BUFFER_SIZE, 0) == -1) {
        printf("Error: Receiving response failed\n");
        exit(0);
    }

    printf("Server response: %s", recv_buffer);

    sprintf(send_buffer, "PASS %s\r\n", argv[3]);
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    if (recv(sockfd, recv_buffer, BUFFER_SIZE, 0) == -1) {
        printf("Error: Receiving response failed\n");
        exit(0);
    }

    printf("Server response: %s", recv_buffer);

    close(sockfd);
    exit(0);
}