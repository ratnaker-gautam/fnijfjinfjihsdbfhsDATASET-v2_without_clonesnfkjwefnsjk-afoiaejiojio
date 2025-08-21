//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define MAX_LINE 1024
#define POP3_PORT 110
#define USER "your_username"
#define PASSWORD "your_password"

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char sendline[MAX_LINE], recvline[MAX_LINE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, "pop.gmail.com", &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    printf("Connected to POP3 server\n");

    sendline[0] = '\0';
    while (strcmp(sendline, ".quit")!= 0) {
        printf("Enter command: ");
        fgets(sendline, MAX_LINE, stdin);
        send(sockfd, sendline, strlen(sendline), 0);
        memset(recvline, 0, sizeof(recvline));
        n = recv(sockfd, recvline, MAX_LINE, 0);
        if (n <= 0) {
            printf("Disconnected from POP3 server\n");
            exit(1);
        }
        printf("%s", recvline);
    }

    close(sockfd);

    return 0;
}