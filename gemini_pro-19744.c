//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110

char *banner;
int sockfd;

void pop3_banner()
{
    char buf[1024];
    int n;

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n < 0)
    {
        perror("recv");
        exit(1);
    }

    banner = strndup(buf, n);
    if (banner == NULL)
    {
        perror("strndup");
        exit(1);
    }

    printf("POP3 banner: %s", banner);
}

void pop3_login(char *user, char *pass)
{
    char buf[1024];
    int n;

    snprintf(buf, sizeof(buf), "USER %s\r\n", user);
    n = send(sockfd, buf, strlen(buf), 0);
    if (n < 0)
    {
        perror("send");
        exit(1);
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n < 0)
    {
        perror("recv");
        exit(1);
    }

    if (strncmp(buf, "+OK", 3) != 0)
    {
        fprintf(stderr, "POP3 login failed: %s", buf);
        exit(1);
    }

    snprintf(buf, sizeof(buf), "PASS %s\r\n", pass);
    n = send(sockfd, buf, strlen(buf), 0);
    if (n < 0)
    {
        perror("send");
        exit(1);
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n < 0)
    {
        perror("recv");
        exit(1);
    }

    if (strncmp(buf, "+OK", 3) != 0)
    {
        fprintf(stderr, "POP3 password failed: %s", buf);
        exit(1);
    }
}

void pop3_stat()
{
    char buf[1024];
    int n;

    snprintf(buf, sizeof(buf), "STAT\r\n");
    n = send(sockfd, buf, strlen(buf), 0);
    if (n < 0)
    {
        perror("send");
        exit(1);
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n < 0)
    {
        perror("recv");
        exit(1);
    }

    if (strncmp(buf, "+OK", 3) != 0)
    {
        fprintf(stderr, "POP3 STAT failed: %s", buf);
        exit(1);
    }

    printf("POP3 STAT: %s", buf);
}

void pop3_list(char *mailbox)
{
    char buf[1024];
    int n;

    snprintf(buf, sizeof(buf), "LIST %s\r\n", mailbox);
    n = send(sockfd, buf, strlen(buf), 0);
    if (n < 0)
    {
        perror("send");
        exit(1);
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n < 0)
    {
        perror("recv");
        exit(1);
    }

    if (strncmp(buf, "+OK", 3) != 0)
    {
        fprintf(stderr, "POP3 LIST failed: %s", buf);
        exit(1);
    }

    while ((n = recv(sockfd, buf, sizeof(buf), 0)) > 0)
    {
        printf("POP3 LIST: %s", buf);
    }

    if (n < 0)
    {
        perror("recv");
        exit(1);
    }
}

void pop3_retr(int msgno)
{
    char buf[1024];
    int n;

    snprintf(buf, sizeof(buf), "RETR %d\r\n", msgno);
    n = send(sockfd, buf, strlen(buf), 0);
    if (n < 0)
    {
        perror("send");
        exit(1);
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n < 0)
    {
        perror("recv");
        exit(1);
    }

    if (strncmp(buf, "+OK", 3) != 0)
    {
        fprintf(stderr, "POP3 RETR failed: %s", buf);
        exit(1);
    }

    while ((n = recv(sockfd, buf, sizeof(buf), 0)) > 0)
    {
        printf("POP3 RETR: %s", buf);
    }

    if (n < 0)
    {
        perror("recv");
        exit(1);
    }
}

void pop3_dele(int msgno)
{
    char buf[1024];
    int n;

    snprintf(buf, sizeof(buf), "DELE %d\r\n", msgno);
    n = send(sockfd, buf, strlen(buf), 0);
    if (n < 0)
    {
        perror("send");
        exit(1);
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n < 0)
    {
        perror("recv");
        exit(1);
    }

    if (strncmp(buf, "+OK", 3) != 0)
    {
        fprintf(stderr, "POP3 DELE failed: %s", buf);
        exit(1);
    }
}

void pop3_quit()
{
    char buf[1024];
    int n;

    snprintf(buf, sizeof(buf), "QUIT\r\n");
    n = send(sockfd, buf, strlen(buf), 0);
    if (n < 0)
    {
        perror("send");
        exit(1);
    }

    n = recv(sockfd, buf, sizeof(buf), 0);
    if (n < 0)
    {
        perror("recv");
        exit(1);
    }

    if (strncmp(buf, "+OK", 3) != 0)
    {
        fprintf(stderr, "POP3 QUIT failed: %s", buf);
        exit(1);
    }
}

int main(int argc, char **argv)
{
    if (argc != 4)
    {
        fprintf(stderr, "Usage: %s <server> <username> <password>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_addr.sin_port = htons(POP3_PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("connect");
        exit(1);
    }

    pop3_banner();
    pop3_login(argv[2], argv[3]);
    pop3_stat();
    pop3_list("");
    pop3_retr(1);
    pop3_dele(1);
    pop3_quit();

    close(sockfd);

    return 0;
}