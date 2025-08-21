//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define MAX_LINE_LENGTH 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in serveraddr;
    char *username = "anonymous";
    char *password = "anonymous@example.com";
    char buffer[MAX_LINE_LENGTH];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Connect to server
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    inet_pton(AF_INET, "ftp.example.com", &serveraddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send username and password
    send(sockfd, username, strlen(username), 0);
    send(sockfd, password, strlen(password), 0);

    // Receive welcome message
    memset(buffer, 0, MAX_LINE_LENGTH);
    recv(sockfd, buffer, MAX_LINE_LENGTH, 0);
    printf("%s\n", buffer);

    // Send command to list files
    char *command = "LIST\r\n";
    send(sockfd, command, strlen(command), 0);

    // Receive file list
    memset(buffer, 0, MAX_LINE_LENGTH);
    recv(sockfd, buffer, MAX_LINE_LENGTH, 0);
    printf("%s\n", buffer);

    // Close socket
    close(sockfd);

    return 0;
}