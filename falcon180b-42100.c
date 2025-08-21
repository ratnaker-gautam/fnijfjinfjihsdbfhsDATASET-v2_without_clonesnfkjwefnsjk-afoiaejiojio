//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/time.h>
#include <time.h>

#define MAX_LINE 1024
#define POP3_PORT 110
#define POP3_USER "your_username"
#define POP3_PASS "your_password"

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[MAX_LINE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("your_pop3_server");
    server_addr.sin_port = htons(POP3_PORT);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Login to server
    char username[50] = POP3_USER;
    char password[50] = POP3_PASS;
    char login[100];
    sprintf(login, "USER %s\r\n", username);
    send(sockfd, login, strlen(login), 0);
    recv(sockfd, buffer, MAX_LINE, 0);
    if (strstr(buffer, "+OK")) {
        sprintf(login, "PASS %s\r\n", password);
        send(sockfd, login, strlen(login), 0);
        recv(sockfd, buffer, MAX_LINE, 0);
        if (strstr(buffer, "+OK")) {
            printf("Login successful!\n");
        } else {
            printf("Login failed!\n");
            exit(EXIT_FAILURE);
        }
    } else {
        printf("Login failed!\n");
        exit(EXIT_FAILURE);
    }

    // List messages
    char list[100];
    sprintf(list, "LIST\r\n");
    send(sockfd, list, strlen(list), 0);
    recv(sockfd, buffer, MAX_LINE, 0);
    printf("Messages:\n%s", buffer);

    // Close connection
    close(sockfd);

    return 0;
}