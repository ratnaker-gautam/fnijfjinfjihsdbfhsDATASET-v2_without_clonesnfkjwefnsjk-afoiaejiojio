//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_LINE_LENGTH 1024
#define IMAP_PORT 143

int main(int argc, char *argv[]) {
    char *server = "localhost";
    char *username = "your_username";
    char *password = "your_password";
    int sockfd, portno;
    struct sockaddr_in serv_addr;
    char buffer[MAX_LINE_LENGTH];

    printf("Connecting to IMAP server...\n");

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    printf("Socket created\n");

    // set server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(server);
    serv_addr.sin_port = htons(IMAP_PORT);

    // connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    printf("Connected to server\n");

    // send login credentials
    sprintf(buffer, "LOGIN %s %s\r\n", username, password);
    send(sockfd, buffer, strlen(buffer), 0);

    // receive server response
    memset(buffer, 0, MAX_LINE_LENGTH);
    recv(sockfd, buffer, MAX_LINE_LENGTH, 0);
    printf("Server response: %s", buffer);

    close(sockfd);

    return 0;
}