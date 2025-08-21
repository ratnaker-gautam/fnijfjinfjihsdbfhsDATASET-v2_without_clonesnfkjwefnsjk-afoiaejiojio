//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 143
#define BUFSIZE 1024

void usage() {
    printf("usage: imapclient <hostname> <username> <password>\n");
    exit(1);
}

int main(int argc, char **argv) {
    int sockfd, fd;
    char *hostname, *username, *password;
    char buf[BUFSIZE];
    struct sockaddr_in servaddr;

    if (argc != 4) {
        usage();
    }

    hostname = argv[1];
    username = argv[2];
    password = argv[3];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(2);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, hostname, &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(2);
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(2);
    }

    fd = open("/dev/null", O_WRONLY);
    if (fd < 0) {
        perror("open");
        exit(2);
    }

    while (1) {
        memset(buf, 0, BUFSIZE);
        if (read(sockfd, buf, BUFSIZE) <= 0) {
            break;
        }

        if (strstr(buf, "OK") != NULL) {
            break;
        }

        if (strstr(buf, "LOGIN") != NULL) {
            sprintf(buf, "LOGIN %s %s\r\n", username, password);
            write(sockfd, buf, strlen(buf));
        }
    }

    while (1) {
        memset(buf, 0, BUFSIZE);
        printf("> ");
        fflush(stdout);
        if (fgets(buf, BUFSIZE, stdin) == NULL) {
            break;
        }

        if (strcmp(buf, "quit\n") == 0) {
            break;
        }

        write(sockfd, buf, strlen(buf));
        while (1) {
            memset(buf, 0, BUFSIZE);
            if (read(sockfd, buf, BUFSIZE) <= 0) {
                break;
            }

            if (strstr(buf, "OK") != NULL) {
                break;
            }

            if (strstr(buf, "*") != NULL) {
                write(fd, buf, strlen(buf));
            }
        }
    }

    close(fd);
    close(sockfd);

    return 0;
}