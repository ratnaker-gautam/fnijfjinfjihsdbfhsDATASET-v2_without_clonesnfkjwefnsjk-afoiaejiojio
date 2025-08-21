//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main(int argc, char **argv)
{
    if (argc != 4)
    {
        fprintf(stderr, "Usage: %s <sender> <recipient> <message>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int sockfd;
    struct sockaddr_in addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(SMTP_PORT);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1)
    {
        perror("connect");
        return EXIT_FAILURE;
    }

    char buffer[1024];
    int n;

    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "HELO %s\r\n", "example.com");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n == -1)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "MAIL FROM:<%s>\r\n", argv[1]);
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n == -1)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "RCPT TO:<%s>\r\n", argv[2]);
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n == -1)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "DATA\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n == -1)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "%s\r\n.\r\n", argv[3]);
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n == -1)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buffer);

    snprintf(buffer, sizeof(buffer), "QUIT\r\n");
    n = send(sockfd, buffer, strlen(buffer), 0);
    if (n == -1)
    {
        perror("send");
        return EXIT_FAILURE;
    }

    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n == -1)
    {
        perror("recv");
        return EXIT_FAILURE;
    }

    printf("%s", buffer);

    close(sockfd);

    return EXIT_SUCCESS;
}