//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define PORT 110
#define MAXLINE 1024
#define TRUE 1
#define FALSE 0
#define CR '\r'
#define LF '\n'
#define CRLF "\r\n"

int main(int argc, char *argv[]) {
    int sockfd, ret;
    struct sockaddr_in server_addr;
    char buffer[MAXLINE];
    char username[MAXLINE];
    char password[MAXLINE];
    char cmd[MAXLINE];
    int state = 0;
    int user_state = 0;
    int pass_state = 0;

    // Initialize socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error: Socket creation failed\n");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    // Connect to server
    ret = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret < 0) {
        printf("Error: Connection failed\n");
        exit(1);
    }

    // Authenticate with server
    while (state == 0) {
        memset(buffer, 0, MAXLINE);
        ret = recv(sockfd, buffer, MAXLINE, 0);
        if (ret <= 0) {
            printf("Error: Server disconnected\n");
            exit(1);
        }
        printf("%s", buffer);
        if (strstr(buffer, "+OK")) {
            state = 1;
        }
    }

    // Send username
    memset(cmd, 0, MAXLINE);
    sprintf(cmd, "USER %s", username);
    send(sockfd, cmd, strlen(cmd), 0);

    // Receive server response
    memset(buffer, 0, MAXLINE);
    ret = recv(sockfd, buffer, MAXLINE, 0);
    if (ret <= 0) {
        printf("Error: Server disconnected\n");
        exit(1);
    }
    printf("%s", buffer);

    // Send password
    memset(cmd, 0, MAXLINE);
    sprintf(cmd, "PASS %s", password);
    send(sockfd, cmd, strlen(cmd), 0);

    // Receive server response
    memset(buffer, 0, MAXLINE);
    ret = recv(sockfd, buffer, MAXLINE, 0);
    if (ret <= 0) {
        printf("Error: Server disconnected\n");
        exit(1);
    }
    printf("%s", buffer);

    // Send list command
    memset(cmd, 0, MAXLINE);
    sprintf(cmd, "LIST");
    send(sockfd, cmd, strlen(cmd), 0);

    // Receive server response
    memset(buffer, 0, MAXLINE);
    ret = recv(sockfd, buffer, MAXLINE, 0);
    if (ret <= 0) {
        printf("Error: Server disconnected\n");
        exit(1);
    }
    printf("%s", buffer);

    // Close connection
    close(sockfd);

    return 0;
}