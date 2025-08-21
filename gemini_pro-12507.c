//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>
#include <sys/time.h>

#define MAX_LINE 1024
#define POP3_PORT 110

struct pop3_command {
    char *command;
    int (*handler)(int, char *);
};

int pop3_user(int sockfd, char *user) {
    char buf[MAX_LINE];
    snprintf(buf, sizeof(buf), "USER %s\r\n", user);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return -1;
    }
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return -1;
    }
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        return -1;
    }
    return 0;
}

int pop3_pass(int sockfd, char *pass) {
    char buf[MAX_LINE];
    snprintf(buf, sizeof(buf), "PASS %s\r\n", pass);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return -1;
    }
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return -1;
    }
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        return -1;
    }
    return 0;
}

int pop3_stat(int sockfd) {
    char buf[MAX_LINE];
    snprintf(buf, sizeof(buf), "STAT\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return -1;
    }
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return -1;
    }
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        return -1;
    }
    printf("STAT: %s\n", buf + 4);
    return 0;
}

int pop3_list(int sockfd) {
    char buf[MAX_LINE];
    snprintf(buf, sizeof(buf), "LIST\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return -1;
    }
    while (1) {
        if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
            perror("recv");
            return -1;
        }
        if (strncmp(buf, ".", 1) == 0) {
            break;
        }
        printf("LIST: %s\n", buf);
    }
    return 0;
}

int pop3_retr(int sockfd, int msgno) {
    char buf[MAX_LINE];
    snprintf(buf, sizeof(buf), "RETR %d\r\n", msgno);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return -1;
    }
    FILE *fp = fopen("email.txt", "w");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }
    while (1) {
        if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
            perror("recv");
            fclose(fp);
            return -1;
        }
        if (strncmp(buf, ".", 1) == 0) {
            break;
        }
        fprintf(fp, "%s\n", buf);
    }
    fclose(fp);
    return 0;
}

int pop3_dele(int sockfd, int msgno) {
    char buf[MAX_LINE];
    snprintf(buf, sizeof(buf), "DELE %d\r\n", msgno);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return -1;
    }
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return -1;
    }
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        return -1;
    }
    return 0;
}

int pop3_quit(int sockfd) {
    char buf[MAX_LINE];
    snprintf(buf, sizeof(buf), "QUIT\r\n");
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return -1;
    }
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return -1;
    }
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        return -1;
    }
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server> <user> <pass>\n", argv[0]);
        return EXIT_FAILURE;
    }
    int sockfd;
    struct sockaddr_in servaddr;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return EXIT_FAILURE;
    }
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }
    char buf[MAX_LINE];
    if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buf);
        return EXIT_FAILURE;
    }
    if (pop3_user(sockfd, argv[2]) == -1) {
        return EXIT_FAILURE;
    }
    if (pop3_pass(sockfd, argv[3]) == -1) {
        return EXIT_FAILURE;
    }
    if (pop3_stat(sockfd) == -1) {
        return EXIT_FAILURE;
    }
    if (pop3_list(sockfd) == -1) {
        return EXIT_FAILURE;
    }
    if (pop3_retr(sockfd, 1) == -1) {
        return EXIT_FAILURE;
    }
    if (pop3_dele(sockfd, 1) == -1) {
        return EXIT_FAILURE;
    }
    if (pop3_quit(sockfd) == -1) {
        return EXIT_FAILURE;
    }
    close(sockfd);
    return EXIT_SUCCESS;
}