//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define BUFFER_SIZE 1024

void main() {
    int sockfd;
    struct sockaddr_in serv_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(PORT);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Login to server
    send(sockfd, "USER username\r\n", strlen("USER username\r\n"), 0);
    send(sockfd, "PASS password\r\n", strlen("PASS password\r\n"), 0);

    // Change directory to post-apocalyptic folder
    send(sockfd, "CWD post-apocalyptic\r\n", strlen("CWD post-apocalyptic\r\n"), 0);

    // List files in directory
    send(sockfd, "LIST\r\n", strlen("LIST\r\n"), 0);
    recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    printf("%s", recv_buffer);

    // Download file
    send(sockfd, "RETR file.txt\r\n", strlen("RETR file.txt\r\n"), 0);
    recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    printf("%s", recv_buffer);

    // Close connection
    close(sockfd);
}