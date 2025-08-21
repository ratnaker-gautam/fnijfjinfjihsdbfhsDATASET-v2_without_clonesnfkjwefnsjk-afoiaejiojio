//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define MAX 1024

void die(char *s) {
    perror(s);
    exit(1);
}

int main(int argc, char **argv) {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        die("socket failed");

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    printf("Connected to server\n");

    while (1) {
        bzero(buffer, MAX);
        printf("Enter command: ");
        fgets(buffer, MAX, stdin);

        n = send(sockfd, buffer, strlen(buffer), 0);
        if (n < 0)
            die("send failed");

        bzero(buffer, MAX);
        n = recv(sockfd, buffer, MAX, 0);
        if (n < 0)
            die("recv failed");

        printf("%s", buffer);
    }

    close(sockfd);
    return 0;
}