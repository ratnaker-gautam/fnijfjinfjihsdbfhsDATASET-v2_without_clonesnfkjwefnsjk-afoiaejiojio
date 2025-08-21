//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 25
#define MAX_LINE 1024

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_line[MAX_LINE];
    char recv_line[MAX_LINE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(0);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(0);
    }

    printf("Connected to server\n");

    while (1) {
        printf("Enter command: ");
        fgets(send_line, MAX_LINE, stdin);
        send(sockfd, send_line, strlen(send_line), 0);
        memset(recv_line, 0, MAX_LINE);
        n = recv(sockfd, recv_line, MAX_LINE, 0);
        printf("Server response: %s\n", recv_line);
        if (strcmp(recv_line, "bye") == 0) {
            break;
        }
    }

    close(sockfd);
    return 0;
}