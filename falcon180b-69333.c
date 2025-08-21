//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER "localhost"
#define PORT 110
#define USER "username"
#define PASS "password"
#define MAX_LINE 1024

int main() {
    int sockfd;
    struct sockaddr_in serveraddr;
    char buffer[MAX_LINE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    // Set up server address
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &serveraddr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    // Authenticate
    char auth[MAX_LINE];
    sprintf(auth, "USER %s\r\n", USER);
    send(sockfd, auth, strlen(auth), 0);

    char pass[MAX_LINE];
    sprintf(pass, "PASS %s\r\n", PASS);
    send(sockfd, pass, strlen(pass), 0);

    // Receive welcome message
    char welcome[MAX_LINE];
    memset(welcome, 0, sizeof(welcome));
    recv(sockfd, welcome, sizeof(welcome), 0);
    printf("Welcome message: %s\n", welcome);

    // List messages
    char list[MAX_LINE];
    sprintf(list, "LIST\r\n");
    send(sockfd, list, strlen(list), 0);

    char response[MAX_LINE];
    memset(response, 0, sizeof(response));
    recv(sockfd, response, sizeof(response), 0);
    printf("Message list: %s\n", response);

    // Close connection
    close(sockfd);
    return 0;
}