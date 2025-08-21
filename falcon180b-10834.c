//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define BUFFER_SIZE 1024

void main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buffer[BUFFER_SIZE], recv_buffer[BUFFER_SIZE];

    if (argc!= 4) {
        printf("Usage:./client <IP address> <username> <password>\n");
        return 0;
    }

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        return 0;
    }

    // Initialize server address structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        return 0;
    }

    // Send username and password
    sprintf(send_buffer, "USER %s\r\n", argv[2]);
    send(sockfd, send_buffer, strlen(send_buffer), 0);
    recv(sockfd, recv_buffer, BUFFER_SIZE, 0);

    sprintf(send_buffer, "PASS %s\r\n", argv[3]);
    send(sockfd, send_buffer, strlen(send_buffer), 0);
    recv(sockfd, recv_buffer, BUFFER_SIZE, 0);

    // Send command to list files
    sprintf(send_buffer, "LIST\r\n");
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    // Receive response and print file list
    n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    while (n > 0) {
        recv_buffer[n] = '\0';
        printf("%s", recv_buffer);
        n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    }

    // Close socket
    close(sockfd);
}