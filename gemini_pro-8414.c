//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define FTP_PORT 21
#define MAX_BUFFER_SIZE 1024

void print_help() {
    printf("Usage: ftp-client <hostname> <username> <password> <command> [arguments]\n");
    printf("Commands:\n");
    printf("  ls: list files\n");
    printf("  cd: change directory\n");
    printf("  get: download file\n");
    printf("  put: upload file\n");
    printf("  bye: disconnect from server\n");
}

int main(int argc, char **argv) {
    if (argc < 5) {
        print_help();
        return 1;
    }

    char *hostname = argv[1];
    char *username = argv[2];
    char *password = argv[3];
    char *command = argv[4];

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Connect to the server
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(FTP_PORT);
    servaddr.sin_addr.s_addr = inet_addr(hostname);
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        return 1;
    }

    // Send the username and password
    char buffer[MAX_BUFFER_SIZE];
    sprintf(buffer, "USER %s\r\n", username);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, MAX_BUFFER_SIZE, 0);
    sprintf(buffer, "PASS %s\r\n", password);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, MAX_BUFFER_SIZE, 0);

    // Send the command
    sprintf(buffer, "%s\r\n", command);
    send(sockfd, buffer, strlen(buffer), 0);

    // Receive the response
    while (recv(sockfd, buffer, MAX_BUFFER_SIZE, 0) > 0) {
        printf("%s", buffer);
    }

    // Close the socket
    close(sockfd);

    return 0;
}