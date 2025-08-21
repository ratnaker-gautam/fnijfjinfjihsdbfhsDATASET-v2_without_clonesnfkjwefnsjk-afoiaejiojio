//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Connect to the FTP server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(21);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Send the FTP command
    char command[1024];
    memset(command, 0, sizeof(command));
    strcpy(command, "USER anonymous\r\n");

    if (send(sockfd, command, strlen(command), 0) == -1) {
        perror("send");
        exit(1);
    }

    // Receive the FTP response
    char response[1024];
    memset(response, 0, sizeof(response));
    if (recv(sockfd, response, sizeof(response), 0) == -1) {
        perror("recv");
        exit(1);
    }

    // Print the FTP response
    printf("%s", response);

    // Close the socket
    close(sockfd);

    return 0;
}