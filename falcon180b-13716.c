//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT 21
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char *server_ip = "127.0.0.1";
    int server_port = PORT;
    char *username = "anonymous";
    char *password = "anonymous@example.com";
    char buffer[BUFFER_SIZE];
    char command[BUFFER_SIZE];
    FILE *fp;

    printf("FTP Client\n");

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Connect to server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);
    server_addr.sin_port = htons(server_port);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    // Login to server
    sprintf(command, "USER %s\r\n", username);
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);

    sprintf(command, "PASS %s\r\n", password);
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);

    // Get directory listing
    sprintf(command, "LIST\r\n");
    send(sockfd, command, strlen(command), 0);
    recv(sockfd, buffer, BUFFER_SIZE, 0);

    printf("Directory listing:\n%s", buffer);

    // Download file
    char filename[BUFFER_SIZE];
    sprintf(filename, "file.txt");

    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error creating file\n");
        exit(1);
    }

    sprintf(command, "RETR %s\r\n", filename);
    send(sockfd, command, strlen(command), 0);

    while ((recv(sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
        fwrite(buffer, 1, strlen(buffer), fp);
    }

    fclose(fp);
    printf("File downloaded successfully\n");

    // Close socket
    close(sockfd);

    return 0;
}