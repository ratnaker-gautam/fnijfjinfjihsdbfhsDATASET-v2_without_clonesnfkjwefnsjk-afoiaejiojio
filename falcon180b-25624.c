//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 25
#define MAXLINE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in servaddr;
    char sendline[MAXLINE];
    char recvline[MAXLINE];
    int n;
    int i;
    char *ptr;

    if (argc!= 2) {
        printf("Usage: %s <server_address>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error: Cannot create socket\n");
        exit(1);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("Error: Cannot connect to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        memset(sendline, 0, MAXLINE);
        printf("Enter command (HELO, MAIL FROM, RCPT TO, DATA, QUIT): ");
        fgets(sendline, MAXLINE, stdin);

        send(sockfd, sendline, strlen(sendline), 0);
        memset(recvline, 0, MAXLINE);

        n = recv(sockfd, recvline, MAXLINE, 0);
        if (n <= 0) {
            printf("Error: Cannot receive data\n");
            exit(1);
        }

        printf("Received: %s", recvline);

        if (strstr(sendline, "QUIT")!= NULL) {
            break;
        }
    }

    close(sockfd);
    return 0;
}