//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define PORT 21
#define SERVER_ADDRESS "ftp.example.com"

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;
    int opt = 1;
    int addrlen = sizeof(cli_addr);
    char buffer[BUFFER_SIZE];
    FILE *fp;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set options on the socket
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Connect to server
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_ADDRESS);
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Login
    send(sockfd, "USER anonymous\r\n", strlen("USER anonymous\r\n"), 0);
    send(sockfd, "PASS anonymous\r\n", strlen("PASS anonymous\r\n"), 0);

    // Change working directory
    send(sockfd, "CWD /\r\n", strlen("CWD /\r\n"), 0);

    // Download file
    sprintf(buffer, "RETR %s\r\n", "example.txt");
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive file
    fp = fopen("example.txt", "wb");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while ((recv(sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
        fwrite(buffer, sizeof(char), strlen(buffer), fp);
    }

    fclose(fp);

    // Close connection
    close(sockfd);

    return 0;
}