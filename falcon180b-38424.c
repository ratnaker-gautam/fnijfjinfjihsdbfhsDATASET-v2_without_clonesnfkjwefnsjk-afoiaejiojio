//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 21
#define MAX_COMMAND_LENGTH 1024
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];
    struct sockaddr_in serv_addr;
    FILE *fp;
    char command[MAX_COMMAND_LENGTH];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set up server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Login to server
    sprintf(command, "USER anonymous\r\n");
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, recv_buffer, BUFFER_SIZE, 0);

    // Change working directory
    sprintf(command, "CWD /\r\n");
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, recv_buffer, BUFFER_SIZE, 0);

    // Download file
    fp = fopen("download.txt", "wb");
    if (fp == NULL) {
        printf("Error opening file for writing\n");
        exit(1);
    }
    sprintf(command, "RETR download.txt\r\n");
    send(sockfd, command, strlen(command), 0);
    while (1) {
        n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
        if (n <= 0) {
            break;
        }
        fwrite(recv_buffer, n, 1, fp);
    }
    fclose(fp);

    // Close connection
    close(sockfd);

    return 0;
}