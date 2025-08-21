//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE 1024
#define POP3_PORT 110

int main(int argc, char *argv[]) {
    int sockfd, n;
    char recv_buf[MAX_LINE];
    char send_buf[MAX_LINE];
    char user[MAX_LINE];
    char pass[MAX_LINE];
    char cmd[MAX_LINE];
    struct sockaddr_in serv_addr;
    int opt = 1;

    // Set socket options
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        printf("Error: setsockopt() failed.\n");
        exit(1);
    }

    // Connect to POP3 server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error: connect() failed.\n");
        exit(1);
    }

    // Authenticate
    printf("Enter username: ");
    fgets(user, MAX_LINE, stdin);
    printf("Enter password: ");
    fgets(pass, MAX_LINE, stdin);
    sprintf(cmd, "USER %s\r\n", user);
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, recv_buf, MAX_LINE, 0);
    if (strstr(recv_buf, "+OK")) {
        sprintf(cmd, "PASS %s\r\n", pass);
        send(sockfd, cmd, strlen(cmd), 0);
        recv(sockfd, recv_buf, MAX_LINE, 0);
        if (strstr(recv_buf, "+OK")) {
            printf("Authentication successful.\n");
        } else {
            printf("Authentication failed.\n");
            close(sockfd);
            exit(1);
        }
    } else {
        printf("Authentication failed.\n");
        close(sockfd);
        exit(1);
    }

    // List messages
    sprintf(cmd, "LIST\r\n");
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, recv_buf, MAX_LINE, 0);
    printf("Messages:\n%s", recv_buf);

    // Retrieve message
    printf("Enter message number: ");
    fgets(cmd, MAX_LINE, stdin);
    n = atoi(cmd);
    sprintf(cmd, "RETR %d\r\n", n);
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, recv_buf, MAX_LINE, 0);
    printf("Message:\n%s", recv_buf);

    // Close connection
    close(sockfd);
    return 0;
}